# Introduction to Yul Inline Assembly

## The Low-Level Landscape

Low-level programming in Solidity can be approached in various ways—picking up the pure binary with opcodes is one way to go about it. But let’s not stop there. There's also `Huff`, a low-level language designed for those who like to have complete control over their contract's bytecode.

Huff gives developers granular control over smart contract bytecode, allowing optimization and customization at a very low level. With Huff, developers can directly manipulate opcodes and tweak the inner workings of a contract for maximum efficiency. It's like opening the hood of a car and being able to adjust each individual component.

For advanced developers, Huff unlocks a whole new realm of possibility. One can craft highly specialized contracts tailored to unique needs or build novel solutions not easily achieved with Solidity alone. Of course, with great power comes great responsibility, so care must be taken when diving into these lower levels.

## Enter Yul: Solidity's Inline Gem

One of the cooler tools we have in our low-level programming toolkit is a language called Yul. It's special for a couple of reasons, and here's why you should perk up: Yule is intrinsically built into Solidity. Imagine being able to write inline Yule or even inline assembly straight in your Solidity code. Sounds like magic, right? But it's very much a reality.

By embedding Yule or assembly right into your Solidity, you're essentially achieving several goals all at once. Your high-level Solidity code remains pristine for the most part, but when you need that extra bit of oomph—be it fine-grained access or a performance boost in specific areas—you can switch to Yule within the same codebase.

Yule gives developers the ability to write low-level EVM code directly inside Solidity smart contracts. This inline approach combines the best of both worlds: easy-to-read Solidity plus powerful and efficient Yule instructions.

Developers can keep business logic at a high level while diving into lower layers for critical paths. The result is gas optimized contracts that are still manageable and modular.

## The Assembly Arsenal

Let's delve into the specifics. The Yule documentation is like a treasure chest, loaded with commands for the EVM dialect. If you're acquainted with Huff, a glance through the Yule command list will give you a sense of déjà vu. We've got the whole gang here: `stop`, `add`, `sub`, `mole`...

>"Diving into the Yule documentation is like walking into a familiar room for the second time; you know what to expect and find comfort in its intricate complexities." - A Blockchain Developer’s Musings

It's these opcodes that give us the power to command the Ethereum Virtual Machine (EVM) and shape our smart contracts with precision. Let's keep scrolling through that list because there's more: `equals`, `is zero`, `and`, `or`, `right shift`, `left shift`, `add`, `mod`, `mole`, m`od Caca 56`... the arsenal is extensive.

But what do these commands mean for your smart contracts? They're the secret sauce to creating more gas-efficient code by tailoring every single computational step your contract takes. The ability to fine-tune like this is not just impressive; it's a game-changer.

With Yule's array of opcodes, developers gain fine-grained control over a contract's inner workings. One can optimize gas usage, reduce contract size, fix issues, and add advanced logic not possible in regular Solidity. It's like having a Swiss army knife for smart contract creation.

## Yule in Action: Crafting Gas-Efficient Smart Contracts

Crafting smart contracts with efficiency in mind is an art. With Yule, we can paint with broader strokes or delve into microscopic details. When we talk about assembly, we talk about raw power—the power to manipulate every aspect of the smart contract on the most basic level.

Let's consider a simple example:

This illustration shows how using Yule in the right place can fine-tune a contract’s behavior, optimizing operations for gas consumption and contract size. Here, we see a high-level Solidity function 'A', which uses inline Yule for a critical operation 'B'. The rest of the function 'A' continues to run on Solidity.

By strategically applying Yule to targeted areas, one can shape the optimal gas flow for a contract. It's like a river that needs precise dams and locks to maximize energy potential. Master developers understand where to place these inline instructions for the best outcome.

Let's explore a real-world case where Yule saved the day...

## When Yule Rescued a Failing Contract


The Solidity Developers Chat forum erupted with activity. User @ultra_dev posted desperately seeking help. Their latest contract kept hitting the block gas limit no matter what they tried. Transactions kept failing and users grew frustrated.

After some back and forth, veteran developer @blockchain_wizard asked to see the source code. Scanning through, her sharp eyes spotted the culprit - an inefficient loop iterating an array in storage. She advised rewriting it in inline Yule to optimize the gas cost.

@ultra_dev took the suggestion and tested it out. To their surprise, it worked! By replacing that small snippet of Solidity with finely tuned Yule opcodes, the contract's gas usage dropped dramatically. It now reliably executed transactions under the block limit. Crisis averted thanks to Yule's raw efficiency.

This real-life example demonstrates the power of selective inline assembly. Like a master sculptor chiseling away imperfections, skilled developers can fix gas hungry areas of a contract. The result is lower costs, happier users, and brought back from the brink of failure.

## Motive
When the code starts running the show, it's all about optimizing every transaction, every function call. The dictum is simple: smart contract development isn't just about building something that works; it's about building something that works with strength, efficiency, and beauty.

In this journey through Solidity's low-level programming, we've covered the ins and outs of using Huff, the integration of inline Yule, and how these tools empower developers with the control and performance they need.

Always remember; the best developers are the ones who blend high-level ingenuity with low-level prowess. So next time you're piecing together your smart contract, consider taking a plunge into Yule or inline assembly. It might not just save some gas; it could propel your contract to stellar performance heights.

Let's look at a simple example of how `Yul` can be used as inline assembly in Solidity.
Let's convert `HorseStore.sol` contract function logic!

```solidity
// SPDX-License-Identifier: GPL-3.0-only
pragma solidity 0.8.20;
​
contract HorseStore {
    uint256 numberOfHorses;
​
    function updateHorseNumber(uint256 newNumberOfHorses) external {
        assembly {
            // YUL GOES HERE
        }
    }
​
    function readNumberOfHorses() external view returns (uint256) {
        assembly {
            // YUL GOES HERE
        }
    }
}
```
In order to access Yul, we just need to wrap our operations in an `assembly` object, as shown above. From here we can access opcodes almost like functions, with the stack layer of consideration abstracted away for us.

```solidity
function updateHorseNumber(uint256 newNumberOfHorses) external {
    assembly {
        sstore(numberOfHorses.slot, newNumberOfHorses)
    }
}
```

In this example we see `sstore()` being used like our SSTORE opcode, with the stack inputs being passed as parameters. The first input is the storage slot we're storing our data to, and the second input is the data we're storing. That's all it takes to `updateHorseNumber`!

```solidity
function readNumberOfHorses() external view returns (uint256) {
        assembly {
            let num := sload(numberOfHorses.slot)
            mstore(0, num)
            return(0,0x20)
        }
    }
```
We have to remember that we can't return or manipulate data in storage, it needs to be in memory for this. In the above function we load the `numberOfHorses` storage slot, store it in memory, and then return the number from memory!

We can see `Yul` is a little bit different from working with Huff or working directly with the stack. It almost abstracts out the stack from our work, taking stack items as 'parameters'.

## Pure Yul Disclaimer

Out of the gate, basically nobody codes in raw Yul. This is entirely optional, and It is not recommend using raw Yul in production unless you have some esoteric reason to.

Seriously, It is more better to get better at `Huff` than grinding `Yul`.Yul's abstraction sometimes feels like you're fighting with the EVM

## Standalone Yul
Let's see how raw Yul would look nonetheless. This section converts `HorseStore.sol` to Standalone `Yul`.

Foundry doesn't like `Yul` being in the `src` folder, so start by creating a `Yul` folder and a file within named `HorseStoreYul.yul`.

The differences can be seen immediately upon starting this contract. For example, we don't use the keyword `contract`, we use `object`. Whenever this object is deployed, it will deploy whatever is inside of the `code` section it contains.

```js
object "HorseStoreYul" {
    code {}
}
```

Alright, unlike Huff, in Yul we have to set up our contract deployment ourselves. The code for this deployment is going to look like:

```js
object "HorseStoreYul" {
   code {
       datacopy(0, dataoffset("runtime"), datasize("runtime"))
       return(0, datasize("runtime"))
   }
}
```
Datacopy, dataoffset and datasize might seem unfamiliar, but these are function within Yul which assist it to access disparate parts of a Yul Object.

![pure-yul1.png](images/pure-yul1.png)

We can see that in our circumstances the `datacopy` function is being used as equivalent to the codecopy opcode, and what does `codecopy` do? Well, it's taking the size and offset of our `runtime code` (we haven't written the `runtime` yet!) and returning it to be copied to the blockchain!

```js
object "HorseStoreYul" {
    code {
        datacopy(0, dataoffset("runtime"), datasize("runtime"))
        return(0, datasize("runtime"))
    }
}
​
object "runtime" {
    code {}
}
```
#### Compiling Yul  
Before we start adding runtime code, lets go over compiling `Yul`, since it can be a little tricky. You'll first need to have the Solidity Compiler installed. You can look at how to install `solc` [here](https://docs.soliditylang.org/en/latest/installing-solidity.html)

>**_Pro-tip_**: I recommend looking at installing `solc` via `solc-select` (available [here](https://github.com/crytic/solc-select)). This will allow you to easily switch between different versions of the solidity compiler as you need!

You can verify your solc installation with `solc --version`.

From here you should be able to run the command:

```bash
solc --strict-assembly --optimize --optimize-runs 20000 yul/HorseStoreYul.yul --bin | grep 60
```

This is going to return the binary of our contract after compilation!

#### Runtime Code

We need to start with a `function dispatcher`!

The function dispatcher here is going to be handled a little differently than Huff.

```js
object "runtime" {
    code {
        // function dispatcher
        switch selector()
        // updateHorseNumber
        case 0xcdfead2e {
​
        }
        // readNumberOfHorses
        case 0xe026c017 {
​
        }
        default {
            revert(0, 0)
        }
    }
}
```

So, what's happening here? We're declaring a `switch` statement for a function `selector()` that we'll define soon. We're defining each case for the switch statement to execute based on the result of `selector()` function.

The first case, we expect to see the function signature of our `updateHorseNumber`, at which case the logic for that function will execute. Likewise, if the function signature of `readNumberOfHorses` is received, that case will trigger and the associated logic will execute.


If neither cases are found, the `default` will trigger and revert the transaction!

We next need to define our `selector()` function.

```js
object "runtime" {
    code {
        // function dispatcher
        switch selector()
        // updateHorseNumber
        case 0xcdfead2e {
​
        }
        // readNumberOfHorses
        case 0xe026c017 {
​
        }
        default {
            revert(0, 0)
        }
​
        /* -- decoding functions -- */
        function selector() -> s {
            s := div(calldataload(0), 0x10000000000000000000000000000000000000000000000000000000)
        }
    }
}
```
Let's breakdown `selector()` a bit because it is wild.

Basically, when this function is called it returns a variable `s`. Return, in Yul, is denoted by `->`, so `return s` == `-> s`.

Then, within the `selector()` function we're dividing our `calldata` (accessed via `calldataload(0)`), by `0x10000000000000000000000000000000000000000000000000000000` and assigning the value to our `s` variable.

>**_Note_**: the number `0x10000000000000000000000000000000000000000000000000000000` is effectively removing 28 bytes from our calldata, leaving us with the first 4 bytes - or `function selector` to compare to our `switch` cases!

#### Switch Case Logic

Now that we've isolated `function selector` from our `calldata`, we should have some logic for it to get routed to base on which `switch case` triggers. Let's start with `updateHorseNumber`

```js
case 0xcdfead2e {
    storeNumber(decodeAsUint(0))
}
```

Both `storeNumber()` and `decodeAsUint()` are functions we'll define ourselves now.

#### decodeAsUint

```js
/* -- decoding functions -- */
        function selector() -> s {
            s := div(calldataload(0), 0x10000000000000000000000000000000000000000000000000000000)
        }
​
        function decodeAsUint(offset) -> v {
            let positionInCalldata := add(4, mul(offset, 0x20))
            if lt(calldatasize(), add(positionInCalldata, 0x20)){
                revert(0, 0)
            }
​
            v := calldataload(positionInCalldata)
        }
```

The `decodeAsUint()` function is taking an `offset` as a parameter (we've passed `0` in our updateHorseNumber switch case) and returns a value `v`. The function determines a `positionInCalldata` by adding `4` (the size of `function selector`) to our `offset` multiplied by `0x20` (32 bytes).

Because for now `offset` is 0, our positionInCallData is going to be starting at 4 bytes, or immediately following our function selector.

We then assign a value to our return value, v. `calldataload()` will load 32 bytes of `calldata` starting from a passed `offset`, which in our case is immediately following our `function selector` and hopefully this will be the value that we're updating!

#### storeNumber

With our `decodeAsUint` function written, let's go back to our switch case for `updateHorseNumber` and start defining the `storeNumber` function. Here's where we're at so far for our `runtime` code:

```js
object "runtime" {
    code {
        // function dispatcher
        switch selector()
        // updateHorseNumber
        case 0xcdfead2e {
            storeNumber(decodeAsUint(0))
        }
        // readNumberOfHorses
        case 0xe026c017 {
​
        }
        default {
            revert(0, 0)
        }
​
        /* -- decoding functions -- */
        function selector() -> s {
            s := div(calldataload(0), 0x10000000000000000000000000000000000000000000000000000000)
        }
​
        function decodeAsUint(offset) -> v {
            let positionInCalldata := add(4, mul(offset, 0x20))
            if lt(calldatasize(), add(positionInCalldata, 0x20)){
                revert(0, 0)
            }
​
            v := calldataload(positionInCalldata)
        }
    }
}
```

Defined storeNumber function looks like this:

```js
default {
            revert(0, 0)
        }
​
function storeNumber(newNumber) {
    sstore(0, newNumber)
}
​
        /* -- decoding functions -- */
```

Because the data being passed to `storeNumber` function has already been decoded (via `decodeAsUint` function), we can just call our `sstore` code, passing it the storage slot of `horseNumber` (0) and the function parameter (`newNumber`).

Let's look at our `readNumberOfHorses` case now!

#### readNumberOfHorses
```js

... 

function storeNumber(newNumber) {
    sstore(0, newNumber)
}
​
function readNumber() -> storedNumber {
    storedNumber := sload(0)
}
​
 /* -- decoding functions -- */
function selector() -> s {
    s := div(calldataload(0), 0x10000000000000000000000000000000000000000000000000000000)
}

...

```

The `readNumber()` function is loading `horseNumber` from storage slot 0 via `sload(0)`. This value is then being passed to `returnUint(v)` which is storing it in memory, and returning 32 bytes (0x20) of data from where it was stored!

Let's see whole contract now:

```js
object "HorseStoreYul" {
    code {
        datacopy(0, dataoffset("runtime"), datasize("runtime"))
        return(0, datasize("runtime"))
    }
}
​
object "runtime" {
    code {
        // function dispatcher
        switch selector()
        // updateHorseNumber
        case 0xcdfead2e {
            storeNumber(decodeAsUint(0))
        }
        // readNumberOfHorses
        case 0xe026c017 {
            returnUint(readNumber())
        }
        default {
            revert(0, 0)
        }
​
        function storeNumber(newNumber) {
            sstore(0, newNumber)
        }
​
        function readNumber() -> storedNumber {
            storedNumber := sload(0)
        }
​
        /* -- decoding functions -- */
        function selector() -> s {
            s := div(calldataload(0), 0x10000000000000000000000000000000000000000000000000000000)
        }
​
        function decodeAsUint(offset) -> v {
            let positionInCalldata := add(4, mul(offset, 0x20))
            if lt(calldatasize(), add(positionInCalldata, 0x20)){
                revert(0, 0)
            }
​
            v := calldataload(positionInCalldata)
        }
​
        function returnUint(v) {
            mstore(0, v)
            return(0, 0x20)
        }
    }
}
```

## Recap

Yul contracts don't use the contract keyword, they have an `object` which will contain a code section. This `code` section will almost always contain your contract deployment logic.

```js
object "HorseStoreYul" {
    code {}
​
    object "runtime" {
        code {}
    }
}
```
There's also a `runtime` object, which contains our contracts `runtime` logic within its `code` section.

The first thing, Just like in Huff and Solidity is employ a `function dispatcher` and that the Yul `function dispatcher` uses `switch` cases to route logic to the case which matches our `calldata`'s `function selector`.

Leveraging helper functions like `decodeAsUint` and `returnUint` to load the necessary data for functions in and out of storage and memory.

```js
function decodeAsUint(offset) -> v {
    let positionInCalldata := add(4, mul(offset, 0x20))
    if lt(calldatasize(), add(positionInCalldata, 0x20)){
        revert(0, 0)
    }
​
    v := calldataload(positionInCalldata)
}
​
function returnUint(v) {
    mstore(0, v)
    return(0, 0x20)
}
```
