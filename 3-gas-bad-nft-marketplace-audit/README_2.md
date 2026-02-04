#### Vacuous

When you have a dumb rule like:

```js
rule sanity {
    satisfy true;
}
```
`Certora` refers to suitations like these as `vacuous` and we can actually add a check into our `.conf` file to validate this sort of things

```js
"rule_sanity": "basic"
```

and when you have this flag in `.conf` file, `certora` will tell you something like `sanity_vacuity: A property is violated`. You will also get the same thing when you that invariant `totalSupplyIsNotNegative`.  



### Parametric Rules

In brief they're rules which take ambiguous methods as parameters and differ from invariants in two key ways:

1. Invariants are also testing after the constructor

2. Invariants are used to assert properties of the storage (between function calls), while parametric rules are used to assert properties of changes in the storage (caused by function calls).

More about Parametric rules [here in the Certora docs](https://docs.certora.com/en/latest/docs/user-guide/parametric.html)

Ultimately, any rule which contains an arbitrary method can be considered a `parametric rule`. What this allows us to do is configure a rule which calls any random method, we can further abstract this and pass the method random calldata and environment variables. A minimalistic example of this would look something like:

```js
rule sanity {
    method f;
    env e;
    calldataarg arg;
    f(e, arg);
    satisfy true;
}
```

### Ghosts and Hooks

#### [Ghost Variables](https://docs.certora.com/en/latest/docs/cvl/ghosts.html)   

At their core, `Ghost Variables` are variable which are declared specifically to be used by `Certora`. Declaring them this way allows them to act as extensions to contract state and their values will mimic the behaviour of contract storage (reverting and resetting when appropriate).

The most common use of `Ghost Variables` is in conjunction with `Hooks` to communication information back to specified `rules`.

#### [Hooks](https://docs.certora.com/en/latest/docs/cvl/hooks.html)  

Hooks allow us to specify an operation which triggers the `hook` and logic that is executed when the `hook` is triggered. For example - any time a particular variable is invoked with `SLOAD` - a `hook` could trigger something to happen.

example:  

![ghosts-and-hooks3](img/ghosts-and-hooks3.png)

>**_NOTE_** The STORAGE keyword was made unnecessarily in later updates to Certora

> ❗ **_PROTIP_**  
We're just hooking SSTORE in our example here, but hooks are compatible with a wide range of EVM opcodes. Check out the full list [here](https://docs.certora.com/en/latest/docs/cvl/hooks.html#evm-opcode-hooks).


#### Init State and Axioms

Unlike Solidity, the ghost variables declared aren't initialized with any value. The `Certora Verification Language (CVL)` requires [Initial State Axioms](https://docs.certora.com/en/latest/docs/cvl/ghosts.html#initial-state-axioms) in order to assign starting points to those variables 

**init_state**:

* Sets the initial state or value of a variable, the starting point

**axiom**:

* declare that something must always hold true. Tells the prover to assume this to always be the case. Acts similar to `require`

Sometimes the varaible that are `ghost` can also be havoced despite using `init_state axiom`.

![analyzing-certora-errors2](img/analyzing-certora-errors2.png)  

Despite setting initial values, the `Certora` prover assumes that these values can be changed at any point unless specifically instructed that they are static, or `persistent`. Effectively the prover recognizes that the ghost variables have been initialized and then starts changing them to random values.

In this particular circumstance, `Certora` had the variable start at 0, but was unsure if this variable could change. The `transferFrom` call, for example, could be calling `mint`!

>❗ **_WARNING_**  
If `Certora` is unsure if a function can interact with a variable - it's going to HAVOC  

![analyzing-certora-errors3](img/analyzing-certora-errors3.png)  

We can see the calls in the trace which resulted in hooks being invoked, we can also see the function call which triggered the HAVOC, let's look a little closer at that.

![analyzing-certora-errors4](img/analyzing-certora-errors4.png)  

Effectively what `Certora` is doing here is recognizing that an external call is being made to an unresolved callee. The prover takes this to mean that any response to this call could potentially call any function in this `GasBadNftMarketplace`. As a result of this uncertainty, Certora will randomize variables (ghosts included) to account for potential state changes from the external call.

The result of this randomization is a return which illustrates any edge case which may break the invariant. In this example, the prover set listingUpdatesCount to 1 and log4Count to 0, breaking that invariant.

#### Persistent Ghosts

The call trace we were provided actually provides a clue we can use to side step this issue of those ghost variables being HAVOC'd.

![persistent-ghosts1](img/persistent-ghosts1.png)  

Certora CVL has a keyword `persistent` which we can use to resolve this issue. You can read more on [Ghosts vs Persistent Ghosts](https://docs.certora.com/en/latest/docs/cvl/ghosts.html#ghosts-vs-persistent-ghosts) in the Certora docs.  

This would technically solve that HAVOC problem, but it's worth considering that while this make the proof *valid*, it does not allow it to be `sound`. Simple put, these external calls could change the value of variables in storage, but the use of the `persistent` keyword is effectively choosing to ignore this.

Applying the `persistent` keyword is going to ignore some real world potentialities that are worth taking into account with the protocol.  

### Method Summaries Introduction

There is a another way, when we don't necessarily want to write off these contingencies - they may cause genuine issues!  

This is where `methods summaries` come into play.  

As detailed in the [Certora Docs](https://docs.certora.com/en/latest/docs/cvl/methods.html), declarations in the methods block come in two flavours, `non-summary declarations` (these are like the ones used in NftMock.conf) and `summary declarations`.

Simply put, `non-summary declarations` use the function logic as defined in the code base. There are situations where the function as defined in the code base isn't ideal to be included in proof however:

* Sometimes the function is too complex

* Sometimes the function is only called by 1 or 2 contracts

* Sometimes we want to provide further assumptions to the prover

    * This allows us to narrow the scope of our verification and avoid a `path explosion`

Alternatively, we have `summary declarations` available to us. These are incredibly powerful in that they allow us to tell the prover to disregard a function as defined by the contract and instead use whatever logic we provide in the declaration.  

If we were to apply this methodology to that totalSupply function, in NftMock.conf, it would look something like this:

```js
function totalSupply() external returns uint256 => ALWAYS(1);
```
The above syntax tells `Certora`, there's a `totalSupply` function, assume it always returns `1`.

There are a number of different summary types we can employ (the above demonstrating the `ALWAYS` type), but more can be read about them in the [Certora Docs](https://docs.certora.com/en/latest/docs/cvl/methods.html#summary-types). Important types to keep in mind will include:  

* View Summaries

* HAVOC Summaries

* Dipatcher Summaries

* Auto Summaries

* Function Summaries

### Method Entries Introduction

This Method block we use, has a lot of variety in what we can do with it. In NftMock.spec we were using one of the simpler methodologies, exact entries.

#### Exact Entries
[Exact entries](https://docs.certora.com/en/latest/docs/cvl/methods.html#exact-entries) are telling the prover 'here's a particular function, on a particular contract, test it'. This can be a little restrictive, but offers a lot of granular control when necessary. Doesnt matter you put the keyword `currentContract` or not, it is a `Exact Entry`.

#### Wildcard Entries
In addition to exact entries however, we have other options available to us, such as [wildcard entries](https://docs.certora.com/en/latest/docs/cvl/methods.html#wildcard-entries).  

What `wildcard entries` allow us to do is abstract out which contract a given function is being called on.

```js
methods {
    function _.totalSupply() external returns(uint256);
}
```

A syntax like the above tells the `Certora` prover to call `totalSupply` on any contract which contains this function! We can take this a step further in our degree of control of these methods by applying a `summary declaration`, asserting that the calling of this function, from any contract, should return a configured value, or behave a configured way.
```js
methods {
    function _.totalSupply() external returns(uint256) => ALWAYS(1);
}
```
This tells `Certora` that any `totalSupply` function, found within any scoped file/contract, should return the value of `1`.


#### Catch-all Entries
Additionally, additionally - there are `catch-all entries`. These function almost opposite to wildcard entries. Catch-all entries allow us to specify that all function of a given contract are to behave the same way.

Applied to the previous example, the syntax would look something like this:

```js
methods {
    function currentContract._() external returns(uint256) => ALWAYS(1);
}
```

The above is telling the `Certora` prover that any function withing the currentContract being verified should always return 1. Perhaps a strange thing to configure in some cases, but you could imagine similar methodologies being applied to libraries which are in scope, but inconsequential to what is being verified at the time.

### Summary Declaration Examples

A simple way to think of `summary declarations` in Certora is as function `override`, like we see in Solidity. Their logic `overrides` the expected behaviour of the contract's function. This is symbolized by the `=>` syntax within a spec file.

There are many types of summaries [options](https://docs.certora.com/en/latest/docs/cvl/methods.html#summary-types) available!

In `GasBad.spec` we have `DISPATCHER summaries` as a example.

A `DISPATCHER summary` set to true tells the prover that a given function can only execute logic as defined by another contract within the scope (from the `files` list we have provided in `conf`). This restricts the behaviour of the function calls in the prover to something predictable and thus validatable.

### Summary Implementations

Considering previous example, We know from the error in the Certora proof we ran that we saw the issue in the safeTransferFrom function. Because this function is calling externally, the prover can't predict what the effects will be, so things HAVOC. This will be a good place to start.

```js
methods {
    function safeTransferFrom(address,address,uint256) external => DISPATCHER(true)
}
```
With the `DISPATCHER` summary set to `true` we're telling the prover not to assume anything about this function and to only draw logic from examples of this function found within *known* contracts (from the `files` list we have provided in `conf`).  

Certora will look through known contracts, searching for a function declaration for `safeTransferFrom` and will only apply that logic to the verification. In the case of GasBad protocol, Certora will see that NftMock.sol is ERC721Enumerable, which inherits from ERC721 ... which means the prover is going to assume this external call does this:

```solidity
function safeTransferFrom(address from, address to, uint256 tokenId) public {
    safeTransferFrom(from, to, tokenId);
}
```

or

```solidity
function safeTransferFrom(address from, address to, uint256 tokenId, bytes memory data) private {
    transferFrom(from, to, tokenId);
    _checkOnERC721Received(from, to, tokenId, data);
}
```

**Dispatcher Function Summary:**  
If "true", Certora will look through its list of known contracts for functions that have matching function signatures. It will then assume the function will act the same as one of the *known* functions.

#### Auto Summaries  

![summary-implementations1](img/summary-implementations1.png)  

[Auto summaries](https://docs.certora.com/en/latest/docs/cvl/methods.html#auto-summaries) effectively represent the Certora prover just trying to figure out what should be happening when not explicitly told. It's specific affect will vary dependent on the type of call being performed. 

In `safeTransferFrom` scenario would be classified as `other calls`, as a result `HAVOC_ECF` is employed, and this is why we see function HAVOCing in test.

#### Further Consideration

Remember, in the methods block right now, we're effectively saying:

```js
methods {
    function currentContract.safeTransferFrom(address,address,uint256) external => DISPATCHER(true)
}
```
The currentContract syntax is implied. So, when the prover is run, it's looking for this function declaration to be contained within the current contract it's verifying. We have an issue, however. Look at how this function is actually being called within `GasBadNftMarketplace.sol`:

```solidity
function listItem(address nftAddress, uint256 tokenId, uint256 price) external {
    ...
    // Interactions (External)
    IERC721(nftAddress).safeTransferFrom(msg.sender, address(this), tokenId);
}
```

This means that the function declaration we're using won't actually be in the contract we're verifying. Fortunately, there is a solution already discussed previously:  

```js
methods {
    function _.safeTransferFrom(address,address,uint256) external => DISPATCHER(true)
}
```
By employing the `wildcard entry` we can avoid issues with where this function is called from. The `wildcard entry` will tell the prover to apply the summary declaration to any function of this signature called from any contract.

Because the scope we're providing the prover includes NftMock.sol, we're instructing `Certora`, through above configuration, to treat every `safeTransferFrom` call as though it behaves like the one in `NftMock.sol` contract.

Now, it's worth pointing out that by employing this declaration this way we're adopting some assumptions. Primarily, we're assuming that NFTs `safeTransferFrom` function won't alter storage and that the `safeTransferFrom` function behaves fairly innocuously. This may not necessarily be a safe assumption, but for the purposes of this example this is fine.

Running the test with these changes, still error persist:  

![summary-implementations4](img/summary-implementations4.png)  

It looks like `safeTransferFrom` function is being called from `NftMock`'s implementation of it, like we'd expect. This function is subsequently calling `_checkOnERC721Received`, and ultimately `onERC721Received`!

We know that onERC721Received is being called on `to` address, which in this case is the `GadBadNftMarketplace`, but from Certora's point of view, this is a random address and the function being called on it could do anything! Certora's response is to HAVOC again, randomizing our ghost variables and breaking our invariant.

Here too, We can add a `wildcard entry` and a `DISPATCHER summary declaration`.

```js
function _.onERC721Received(address, address, uint256, bytes) external => DISPATCHER(true);
```

>❗**_IMPORTANT_**  
While we expect this to solve this HAVOC issue with the prover, it's always important to consider the restrictions we're putting on the validity of the verification. If these functions don't always perform this way, this may be a bad idea!

Running this again:   

![summary-implementations6](img/summary-implementations6.png)  

Well obviously this would HAVOC, `call` can *literally* do anything! As we've seen, if a situation arises which Certora can't predict outcomes of, it's going to let slip its dogs of war (cry HAVOC), breaking the invariant.  

The verification is HAVOCing because Certora didn't know how to resolve the low level call function executed within withdraw Proceeds. So, how do we account for these arbitrary calls with the prover? -->

### Optimistic Fallback Prover Args

Introducing: [Prover Arguments](https://docs.certora.com/en/latest/docs/prover/cli/options.html#prover-args)  

Prover arguments (prover_args) are CLI (or conf file) options which can be used to fine tune the behaviour of the prover.  

For the purpose to solve this low-level `call` issue, we can employ `optimistic_Fallback` option in the `.conf` file.  

### Vacuity

![vacuity1](img/vacuity1.png)  

Simply put, vacuity defines a situation in which the assertion is effectively unchecked, because we aren't supplying the prover an input that satisfies the spec.

⭐ **FV should be used especially when you have math heavy implemetation or assembly level implementaion of the protocol. And if the protocol has both solidity and alongside assembly level (yul/opcodes) implementation you should make sure that low level version should behave exactly as the solidity implementation.**

### Method Filtering

Consider a rule:

```js
rule sanity {
    method f;
    env e;
    calldataarg arg;
    f(e, arg);
    satisfy true;
}
```
Now, in this configuration, method f would represent any function within the scoped codebase which can be called with any calldata in any environment. We can assert a little more control over to which methods the parametric rule applies by implementing filters.  

![method-filtering1](img/method-filtering1.png)  

This methodology should be similar to employing a require statement such as:

```js
require(f.selector == "0xt4aB0fe5f"); // made up selector
```
```js
rule calling_any_function_should_result_in_each_contract_having_the_same_state(method f){
    env e;
    calldataarg args;
    gasBadNftMarketplace.f(e, args);
    nftMarketplace.f(e, args);
}
```
With things as we've set them up, we'd expect the rule to call the same method on each of in-scope contracts ... except the [Certora Documentation](https://docs.certora.com/en/latest/docs/cvl/rules.html#parametric-rules) says this is wrong.

![finishing-the-rule1](img/finishing-the-rule1.png)  

So, this means we'll need to use a different variable for the method called on each contract. The catch is, we need to assure the same method is called on each, this is where we'll use a require to ensure the selectors of both arbitrary methods match.

```js
rule calling_any_function_should_result_in_each_contract_having_the_same_state(method f, method f2){
    require(f.selector == f2.selector);

    ...
​}
```

We also need to add the parameter `e` (env e), when calling those getter functions in the `assert` and `require`. Otherwise the error may occur, that says:

![finishing-the-rule2](img/finishing-the-rule2.png)  

The error is telling us we have a missing environment variable, even though we tagged these functions as `envfree`...  
```js
function getListing(address,uint256) external returns (INftMarketplace.Listing) envfree;
function getProceeds(address) external returns (uint256) envfree;
```

Remember, these calls above are equivalent to:

```js
function currentContract.getListing(address,uint256) external returns (INftMarketplace.Listing) envfree;
function currentContract.getProceeds(address) external returns (uint256) envfree;
```

This doesn't align with how we're calling these functions in our rule:

```js
    require(gasBadNftMarketplace.getProceeds(e, seller) == nftMarketplace.getProceeds(e, seller));
```
Because of this, we need to add the environment variable `e` to our function calls, telling `Certora` where this rule should be applied.  

Running prover again:

![finishing-the-rule4](img/finishing-the-rule4.png)  

This is actually a product of how we're handling the functions in `GasBad.spec`.

```js
require(gasBadMarketplace.getProceeds(e, seller) ==
  marketplace.getProceeds(e, seller));
require(gasBadMarketplace.getListing(e, listingAddr, tokenId).price ==
  marketplace.getListing(e, listingAddr, tokenId).price);
require(gasBadMarketplace.getListing(e, listingAddr, tokenId).seller ==
  marketplace.getListing(e, listingAddr, tokenId).seller);
```

Because we're using `require` statements, instead of a `filter block`, `Certora` *recognizes calls that don't satisfy these requires as unsound and thus flags them as failing `sanity` check*. If we look closely, we can see the calls with were successfully verified were those in which the function signatures match between the implementations, while those without matches fail this `sanity` check.

![finishing-the-rule5](img/finishing-the-rule5.png)

> ❗ **_PROTIP_**  
We could set `"rule_sanity": "none"`, in order for these sanity checks to reflect passed, but we should always be cautious when removing these check.