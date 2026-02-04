# Horse Store

When you compile the file `srchorseStoreV1HorseStore.sol` and open `out/HorseStore.sol/HorseStore.json` you can see something like:  

![huff-yul-opcodes-2](images/huff-yul-opcodes-2.png)

Locate the outputs `bytecode` and `deployedBytecode`

you can also output these using forge command:  

```bash
$ forge inspect HorseStore bytecode
$ forge inspect HorseStore deployedBytecode
```

When interacting with any smart contract, whether during its creation or subsequent transactions, there's an essential component at play, `calldata`. It's the raw bytes or raw data that you're sending to the blockchain.

#### What is Calldata?

Call data is the string of information that you send alongside a transaction to instruct the smart contract on the blockchain. It's similar to input parameters passed to a function in traditional programming, telling the smart contract what action you want it to take.

Let's visualize this - pull up any transaction in Etherscan and scroll to the bottom. You should see a bunch of hex data.

Each byte, which corresponds to two hex characters, essentially represents an opcode—or operational code—that the Ethereum Virtual Machine (EVM) recognizes (there are some exceptions). Opcodes are the machine-readable instructions that detail how the EVM should manipulate data.

#### Understanding Opcodes

As humans, we're not wired to effortlessly comprehend machine-code or binary. Manually instructing thousands of transistors is just not something we're good at. Because of this, we turn to higher-level programming languages like Solidity that are easier for humans to understand!

However, it's crucial to remember that the EVM doesn't understand Solidity; it operates at the lowest level of code. It's a machine that needs explicit instructions to work with data, whether storing it, memorizing it, or stacking it. These instructions are the aforementioned opcodes.

#### Diving Into Code Examples

To illustrate further, each pair of hex digits in the smart contract reflects a single opcode. But there are instances, such as when larger values are 'pushed' onto the stack, that the pattern alters a bit. Regardless, the crux is that these opcodes, whether signifying `PUSH1` or `MSTORE` (for memory storage), orchestrate the execution of calldata instructions.

#### The Evolution of Opcodes

The beauty of Ethereum is its adaptability. Opcodes aren't set in stone; they evolve through Ethereum Improvement Proposals (EIPs). Recently, a new opcode, `PUSH0`, made its debut, expanding the EVM's vocabulary.

Remember, the essence of a smart contract is the synergy of opcodes composing executable contract code, each opcode taking a transformative journey from a mere hex digit to a commanding force in the blockchain realm.

## Huff

If you've ever worked with Solidity, you know it's the go-to language for writing Ethereum smart contracts. However, by learning Huff, a doorway to the deeper mechanisms of smart contracts swings wide open. Rewriting smart contracts in Huff provides clearer insight into the inner workings of the EVM, and more granular control over a contract's operations.

#### Installing Huff

First, install `huffup`, a version control manager for the Huff Compiler:

```bash
$ curl -L get.huff.sh | bash
```
NOTE: This installs the `huffup` binary, but does not guarantee it is added to your path. If you get an error like `huffup: command not found`, you will need to source your path by running `source ~/.bashrc` or `source ~/.zshrc`. Alternatively, you can open a new terminal window.

Now, with `huffup` installed and in your path, you can simply run `huffup` to install the latest stable version of `huffc` (the huff compiler).

### Rewriting Solidity Contracts in Huff

`src/horseStoreV1/HorseStore.huff`

Rewriting in Huff teaches how smart contracts work at the lowest level and provides deeper understanding of EVM opcodes. Because the Huff and Solidity contracts should be identical, you can write one test suite and apply it to both, known as differential testing.

### A Closer Look at Call Data with Huff
Lets start by taking a closer look at what's happening during transactions on the blockchain. I'll remind you of the code for `HorseStore.sol` below.

```solidity
​
// SPDX-License-Identifier: GPL-3.0-only
pragma solidity 0.8.20;
​
contract HorseStore {
    uint256 numberOfHorses;
​
    function updateHorseNumber(uint256 newNumberOfHorses) external {
        numberOfHorses = newNumberOfHorses;
    }
​
    function readNumberOfHorses() external view returns (uint256) {
        return numberOfHorses;
    }
}
```

By deploying this contract in remix and calling the updateNumberOfHorses() function, we're provided an output that looks like this:

![function-dispatching-1](images/function-dispatching-1.png)

We're most interested in the `input` data.

```solidity
0xe026c0170000000000000000000000000000000000000000000000000000000000000001
```

#### How Call Data Works

At first glance this input data may seem like a "jumble of numbers". This input is called the **calldata**, and it is crucial because it tells the smart contract what task to perform.

So, we're left with a few questions

1. Where did this data come from? How did Remix know to send this data?

2. How does Remix know to update the number of horses with this data?

We're going to answer these questions with Huff!

We know every function in Solidity has a **signature** - a unique identifier formed by hashing its name and input types. The first 4 bytes of the calldata correspond to the function selector.

So when you call `updateNumberOfHorses`, Remix sends the selector `0xe026c017` at the start of the calldata. This acts like an address, telling Solidity which specific function you want to call.

You can confirm this function selector in Foundry with the command:

```bash
$ cast sig "updateHorseNumber(uint256)"
output: 0xe026c017
```

### Function Dispatching

Behind the scenes, Solidity has a function dispatcher that matches the selector to the intended function and routes the call accordingly. This dispatching is handled natively when the solidity is compiled.

However, if writing in a lower-level language like Huff, you have to manually set up the dispatcher yourself to connect calldata to functions. This gives more control but requires extra work.

### Putting It Together
In summary, here is the full process when calling a function:

Your calldata is sent to the smart contract

Smart contract sees the function selector in the first 4 bytes

Dispatcher uses selector to route call to correct function

Function executes based on the calldata

So while calling functions may seem magical, there are underlying mechanisms that enable this to work.

### Huff vs Solidity
The core concepts around calldata and dispatching apply whether using Huff or Solidity. The key difference is Huff operates at a lower level so you manage more of these details directly.

Remix and Solidity handle a lot of this complexity behind the scenes. But understanding what's happening underneath is valuable for any blockchain developer.

In a way, sending our `calldata` to the blockchain is like executing a Python or JavaScript script. We need to begin with an `entry point` in order for our `calldata` to be processed.

In Huff, this entry point is called `MAIN`. Essentially, `MAIN` in the binary becomes the recipient of your calldata and orchestrates its execution.

Our `MAIN` macro in Huff is going to look like this:

```huff
#define macro MAIN() = takes(0) returns(0) {}
```

Above, we see how a macro is defined in Huff. The skeleton of our MAIN macro is outlined with the takes and returns syntax specifying the stack operations it will perform, but let's not get ahead of ourselves.

To validate our setup, we can compile our Huff code. By running `huffc` on our source file:

```bash
huffc src/horsestore/v1/horsestore.huff
```
If all goes well, you should see `Compiling...` with no output. This is good news!

Curious to see the bytecode? Run the command with a `-b` flag:
```bash
huffc -b src/horsestore/v1/horsestore.huff
```
You should receive an output that looks like this:
```bash
60008060093d393df3
```
This bytecode is comprised of `Op Codes` which, as we mentioned previously, are the instructions we are telling the EVM to execute.

**_Essential_**: You should add the Huff Extension to syntax highlighting for better readibility

![huff-syntax-highlighting-1](images/huff-syntax-highlighting-1.png)

### Bytecode Breakdown

Most compiled contracts have at least 3 distinct sections:

* Contract Creation

* Runtime

* Metadata

>The Solidity compiler is nice in that it adds a bit of opcode syntax in the form of an INVALID code between each of these distinct sections.

### Contract Creation
The `contract creation` section of the bytecode is what tells the blockchain to actually store a contract in the database. It says "*Hey, take the binary after me, and stick it on-chain.*"

What we're seeing as an output when we run `huffc src/horseStoreV1/HorseStore.huff` is the bytecode which represents this contract creation in opcodes. Even though we don't have any logic or Runtime code in our contract, Huff is smart enough to know that we need these operations in order to create the contract at all.

By the time we complete our Huff implementation, we should have bytecode generated for both contract creation and runtime. We could include metadata, but for our purposes we won't.

>**_Note_**: Solidity and Vyper natively add metadata to their smart contracts

### Opcode: CODECOPY
Represented by the hexadecimal `39`, this opcode is a clear indication of where Contract Creation occurs in bytecode (though this can also be seen in Runtime).

Let's take a look at our Huff contract's output again:

```bash
60008060093d393df3
```
Just as expected, we can see the `39` opcode 6 places from the right. This is our flag indicating the creation of our Huff contract on-chain!

You can look at [evm.codes](https://www.evm.codes/?fork=shanghai) for an interactive way to learn more about specific opcodes in an interactive way.

## Understanding Solidity Variables and the Ethereum Virtual Machine (EVM)

Let's look again at Horse Store contract:

```solidity
// SPDX-License-Identifier: GPL-3.0-only
pragma solidity 0.8.20;
​
contract HorseStore {
    uint256 numberOfHorses;
​
    function updateHorseNumber(uint256 newNumberOfHorses) external {
        numberOfHorses = newNumberOfHorses;
    }
​
    function readNumberOfHorses() external view returns (uint256) {
        return numberOfHorses;
    }
}

```
In this example, `numberOfHorses` is a storage variable, it's going to persist on-chain after an execution completes. However, if we were to add a variable like `uint256 hello = 7` to our `updateHorseNumber()` function...

```solidty
function updateHorseNumber(uint256 newNumberOfHorses) external {
    uint256 hello = 7;
    numberOfHorses = newNumberofHorses;
}
```
...this variable is held in memory while the function is executing and is discarded once execution completes and will be inaccessible.

How does Solidity determine how these variables are handled? Let's reformat our earlier questions:

1. Where did this data come from? How did Remix know to send this data?

    a. 0xe026c0170000000000000000000000000000000000000000000000000000000000000001

    b. How does the EVM know how to interpret/interact with data?

2. How does Remix know to update the number of horses with this data?

As developers, we usually let Solidity handle these complexities automatically. It silently allocates calldata, governs memory usage during execution, and seamlessly switches between variable types. But here's the twist: when coding in low-level bytecode, we are responsible for managing memory allocation.

Let's examine this brilliant visual that prominent developer Pascal shared on Twitter:

![evm-the-stack-1](images/evm-the-stack-1.png)

Focus on the areas **Stack**, **Memory**, and **Storage**.

#### The Stack

When we want to perform computations on data, we have to consider where the data will be stored and the order of our computations. Of all the spaces in the image above, the cheapest location for this (from the perspective of gas) is going to be on the stack.

If we take a look at the `ADD` opcode in [evm.codes](https://www.evm.codes/?fork=shanghai) we can see how this addition operation actually works.

![evm-the-stack-2](images/evm-the-stack-2.png)

**The stack** can quite literally be thought of as a stack. New operations must be placed on the top of the stack and processed or reallocated before operations lower in the stack can be performed. Hopefully this image will help clarifying the concept.

![evm-the-stack-3](images/evm-the-stack-3.png)

There are two more locations: **Memory** & **Storage**

![memory-and-storage-1](images/memory-and-storage-1.png)

As depicted above, unlike the stack, data can be stored and retrieved from any slot available.

The **important distinctions** to keep in mind when considering memory and storage are:

* Memory is temporary and data will be cleared when an operation completes.

* Storage is persistent and data will remain accessible when an operation completes.

In addition to these, accessing data in `storage` is much more expensive than that of data in `memory`. This can be seen clearly when comparing the appropriate opcodes at [evm.codes](https://www.evm.codes/?fork=shanghai), look the `SSTORE` and `MSTORE` opcode.
looking at the description of these opcodes, we can see clearly to what "more expensive" mean. The difference in gas when accessing data in `storage` is **massive**.

### Understanding Stack Operations in Programming
Let's look at a practical example of how the stack operates with two common opcodes `PUSH1` and `ADD`.

**RECAP**: The `ADD` opcode takes the top two items on the stack and returns the sum of these items - placing this sum on the top of the stack.

You may be asking "**How does data get added to the stack to begin with?**". This is where `PUSH` comes in. By navigating to [evm.codes](https://www.evm.codes/?fork=shanghai) we can see that there is a different `PUSH` code, pending the byte size of the data we're adding to the stack!

#### Understanding PUSH and ADD

![push-and-add-opcodes-1](images/push-and-add-opcodes-1.png)

If we were then to call the `ADD` opcode, it's going to take the top 2 items on our stack, sum them and add this sum back to the top of our stack.

![push-and-add-opcodes-2](images/push-and-add-opcodes-2.png)

>**_Remember_**: Were there three items in our stack, the `ADD` opcode would only sum the top two items, the result would be pushed to the top of the stack, leaving the first item in our stack untouched.

### Applying things in huff

look at the contract `HorseStore.huff` again.

```huff
#define macro MAIN() = takes(0) returns(0) {}
```

Now, we have to make this contract dispatch our `calldata` such that when we `updateHorseNumber` the number is actually updated?

We know that when we call our `updateHorseNumber()` function, we're sending this blob of data:

```bash
0xe026c0170000000000000000000000000000000000000000000000000000000000000001
```
Our next step is going to be finding the function selector in this data and routing it to the code that updates horses.

Now, Huff is smart enough to infer `PUSH` opcodes from the data being passed.

What this means is, in Huff, these two methods are effectively equal:

```huff
#define macro MAIN() = takes(0) returns(0) {
    PUSH0 0x00
}
```

```huff
#define macro MAIN() = takes(0) returns(0) {
    0x00
}
```
Our first operation, is going to be pushing 0 to the stack with `0x00` as shown above. The reason for this will be made more clear as we continue.

Currently our contract will push 0 to the stack, no matter what `calldata` is sent to it. Let's look at how this change in our contract is reflected in the contract's bytecode.

If you remember, our empty `MAIN` macro returned `60008060093d393df3` as the `Contract Creation` section of it's bytecode. If we run `huffc -b src/horseStoreV1/HorseStore.huff` on our new contract we should see something like this:

```huff
60008060093d393df35F
```
Looking closely, we see 5F appended to the end of our previous bytecode string, look at [evm.codes](https://www.evm.codes/?fork=shanghai), it will show that hex `5f` represents `PUSH0`. 

Alright, eventually someone is going to send our contract some `calldata` and we need to determine what to do with it. We do this by deriving the `function selector` from the first 4 bytes of the `calldata` being sent.

Fortunately we have an opcode just for this purpose! `calldataload` will allow us to load our `calldata` onto the stack.

[calldataload-1](images/calldataload-1.png)

So we can see the `calldataload` opcode is going to take whatever is on top of our stack, and use it as the `bytes offset`. Since we want to capture our whole function selector, we set this offset to 0 by using `PUSH0` as the operation prior to `calldataload`.

Our Huff contract utilizing the `calldataload` opcode should look like this for now:

```huff
#define macro MAIN() = takes(0) returns(0) {
    0x00           // [0]
    calldataload   // [calldata]
}
```
Our ultimate goal is to access the `function selector` of the `calldata` sent to our contract.

```solidity
0xe026c0170000000000000000000000000000000000000000000000000000000000000001
```

To achieve this, there's an opcode we can use!

### Opcode: shr

In [evm.codes](https://www.evm.codes/?fork=shanghai) search for shr. This stands for `Shift Right` and is precisely the tool we need.

In order to use this opcode, we need 2 items on the stack

    * shift: number of bits to shift to the right
    * value: 32 bytes to shift

let's take a simple example:

Consider below:

```bash
0x0102 (2 bytes)
1 byte = 8 bits
```

It's important to remember that the shr opcode is how many bits we're shifting to the right, *not bytes*.

This means we can rewrite our hex in binary to see it's bits representation. We can use the command `cast --to-base 0x0102 bin` to have the binary output for us.

```bash
0b100000010
```
In the above `1` represents `01` and `00000010` represents `02`.

>**_Note_**: It may seem like we're only having 9 bits returned to us, but the value of 1 is being truncated. 1 in this circumstance is equivalent to 00000001

So, let's say we want to `shr` 2 *bits* from our value of `0b100000010`. This is going to remove the two right most digits and shift everything else to the right. Our output should be `0b001000000`

We can then use Foundry once more to see what this value would be in hex:

```bash
cast --to-base 0b001000000 hex
```
The output we receive is `0x40`!


#### evm.codes Playground
evm.codes provides us a brilliant [playground](https://www.evm.codes/playground) to test some this out and perform a sanity check on our math!

[evm-playground-1](images/evm-playground-1.png)

By clicking `Run` in the playground we can then step through each opcode and see how it affects our `memory`, `stack`, `storage` and `return` values.

Stepping through our first operation, we can see that 102 is added to our stack.

[evm-playground-2](images/evm-playground-2.png)

The second operation adds 4 to the top of our stack.

[evm-playground-3](images/evm-playground-3.png)

And our final step leaves us with 10 on our stack.

[evm-playground-4](images/evm-playground-4.png)

This is a hex value which we know we can convert using `cast --to-base 0x10 dec`. We indeed get 16!

#### Coming back to HorseStore.huff

```huff
#define macro MAIN() = takes(0) returns(0) {
    0x00             // [0]
    calldataload     // [calldata (32)]
}
```
The calldata we've added to our stack is the first 32 bytes of the calldata sent to our contract.

```solidity
0xe026c01700000000000000000000000000000000000000000000000000000000
```

We only need the `function selector`, or the first 4 bytes. In order to isolate this section of the `calldata` we will need to utilize `shr` to shift 28 bytes to the right.

>**_Remember_**: `shr` takes the number of bits to shift. 28 x 8 = 224 bits. Use `cast --to-base 224 hex` to glean that this number is `0xe0` in hexadecimal format.

```huff
#define macro MAIN() = takes(0) returns(0) {
    0x00             // [0]
    calldataload     // [calldata (32)]
    0xe0             // [0xe0, calldata (32)]
}
```
And our stack should look like this:

![shr-calldata-1](images/shr-calldata-1.png)

Our final step to isolate the `function selector` from our received `calldata` is going to be executing the `shr` operation, exciting!

```huff
#define macro MAIN() = takes(0) returns(0) {
    0x00             // [0]
    calldataload     // [calldata (32)]
    0xe0             // [0xe0, calldata (32)]
    shr              // [function_selector]
}
```
The stack now:

![shr-calldata-2](images/shr-calldata-2.png)

Now, we finally have our `function selector` on the stack and we can finally start to do some function dispatching!

#### Routing the call

As, We have the function selector on our stack. Now we want to route the `calldata` to the correct function. In Solidity, this is handled for us, but when we're programming in byte code we need to explicitly tell the EVM what's being done.

Alright, now that we have the function selector, we're going to proceed by doing a couple of comparisons and `jump` to the data associated with the selector.

In HorseStore.sol we've got two functions `updateHorseNumber()` and `readNumberOfHorses()`. Simple put, we're going to say:

If f_select == updateHorseNumber -> jump to that data in the contract
If f_select == readNumberOfHorses -> jump to that data in the contract

Our function selectors for these functions are as follows:

```bash
updateHorseNumber = 0xcdfead2e
readNumberOfHorses = 0xe026c017
```
These selectors can be determined by running `cast sig "updateHorseNumber(uint256)"` and `cast sig "readNumberOfHorses()"` respectfully. Once we have these signatures, there's an opcode we can use to check equality, the `EQ` opcode! Let's review how it works in [evm.codes](https://www.evm.codes/?fork=shanghai).

![opcode-eq-1](images/opcode-eq-1.png)

The `EQ` opcode takes the top item on our stack and compares it to the next item in the stack. This opcode will return `1` if the values compared are equal and `0` if they are not equal.

currently,

```huff
#define macro MAIN() = takes(0) returns(0){
    0x00
    calldataload
    0xe0
    shr   // [function_selector]
}
```

Our stack currently has the isolated `function selector` from our received `calldata` on it, so to perform our comparison we'll need to PUSH our function selector to the stack and then execute the `EQ` operation! Our contract (and stack) are going to look this like as a result:

```huff
#define macro MAIN() = takes(0) returns(0){
    0x00
    calldataload
    0xe0
    shr        // [function_selector]
    0xcdfead2e // [0xcdfead2e, function_selector]
    eq         // [0xcdfead2e==function_selector]
}
```
### Opcode: `JUMP` & `JUMPI`
Our next step will be routing this call to the correct `Program Counter` for that function. We'll do this using the `JUMP` or `JUMPI` opcodes, lets look at what they do in [evm.codes](https://www.evm.codes/?fork=shanghai).

**JUMP** - alters the **Program Counter**, thus breaking the linear path of the execution to another point in the deployed code. It is used to implement functionalities like functions.

**JUMPI (JUMP IF)** - may alter the program counter, thus breaking the linear path of the execution to another point in the deployed code. It is used to implement functionalities like loops and conditions.

Here, we're going to use `JUMPI` since we want to `JUMP` if our `function selector` comparison returns `True`.

[jump-and-jumpi-1](images/jump-and-jumpi-1.png)

We can see that `JUMPI` takes two stack inputs. The first is a `counter`, which is the new `program counter` our code execution will continue from. In our example, this is our function location, this is where we want our calldata to be processed. The second input simply determines whether or not the `program counter` should be adjusted. If this value is 0, the current `program counter` is incremented, if the value is `anything else` - the `program counter` will be set to whatever our first input is.

**Program Counter** - The Program Counter (PC) encodes which instruction, stored in the code, should be next read by the EVM. The program counter is usually incremented by one byte, to point to the following instruction, with some exceptions. For instance, the PUSHx instruction is longer than a single byte, and causes the PC to skip their parameter. The JUMP instruction does not increase the PC's value, instead, it modifies the program counter to a position specified by the top of the stack. JUMPI does this as well, if its condition is true (a nonzero code value), otherwise, it increments the PC like other instructions. - [evm.codes](https://www.evm.codes/about)

With a new understanding of our `JUMPI` opcode and how `program counters` work, we next need to set up 2 things in our `HorseStore.huff` contract.

* Create a macro which represents our `updateHorseStore` function logic

* Define the `program counter` for this macro

```huff
#define macro MAIN() = takes(0) returns(0){
    0x00
    calldataload
    0xe0
    shr        // [function_selector]
    0xcdfead2e // [0xcdfead2e, function_selector]
    eq         // [true/false]
    updateJump // [updateHorseNumberProgramCounter, true/false]
    jumpi      // []
​
    updateJump:
        SET_NUMBER_OF_HORSES()
}
​
#define macro SET_NUMBER_OF_HORSES() = takes(0) returns(0){}
```

Here, `updateJump` is pointing to the program counter of `SET_NUMBER_OF_HORSES()`. Now, our JUMPI opcode is going to take our `SET_NUMBER_OF_HORSES()` program counter from the top of the stack, and the next value down. We'll jump to the location of the given `program counter` if this second value is **anything other than 0**.
Once the `JUMPI` operation is executed, our stack is empty!

Run `huffc src/horseStoreV1/HorseStore.huff -b` to see the changes in the bytecode.

Let's go to [evm.codes playground](https://www.evm.codes/playground) and there's actually a convenient method, build into Huff, that allows us to retrieve the runtime bytecode of our compiled contract!

```bash
$ huffc src/horseStoreV1/HorseStore.huff --bin-runtime
output: 5f3560e01c63cdfead2e1461000f575b
```
You can paste the returned runtime bytecode into the evm.codes playground and can see it excuting opcode-by-opcode.

![jumpdest-1](images/jumpdest-1.png)

By adding the runtime bytecode to the playground, we're presented with almost exactly what we wrote in Huff, converted to pure opcodes. Something that's going to stand out is the `JUMPDEST` code.

### Opcode: `JUMPDEST`

Previously, we'd set updateJump as a pointer to our program counter of `SET_NUMBER_OF_HORSES()`.  This is only partially true. When a `JUMP` or `JUMPI` opcode is executed, it requires a stack input of a `valid jump destination`. Huff's syntax allows us to define `updateJump` as a new `valid jump destination` before our `JUMPI` operation is executed.

```huff
updateJump: SET_NUMBER_OF_HORSES(); // sets the compiled location of the SET_NUMBER_OF_HORSES macro as a valid jump destination.
```
Till now,    

* Op Codes 1-4 - isolating `function selector` from received `calldata`

* PUSH4 - Pushes our known `function selector` to the stack

* EQ - Compares our isolated `function selector` to our known selector and returns 0/1

* PUSH2 - Adds our jump destination to the stack

* JUMPI - Jumps to our destination if the value returned by EQ is anything other than 0

* JUMPDEST - An empty stack at our jump destination

![jumpdest-2](images/jumpdest-2.png)

### Duplicating Stack Items

At this point, what we've written will handle calldata which pertains to the updateHorseNumber function selector. We need to ask ourselves - "*How are we going to handle if a different selector is passed with our received `calldata`?*"

We could do another comparison, but if we haven't jumped anywhere, our stack is empty. We would have to again derive what the calldata's function selector is from scratch, implementing another round of `calldataload` and `shr`. There may be a better way...

```huff
#define macro MAIN() = takes(0) returns(0){
    0x00
    calldataload
    0xe0
    shr        // [function_selector]
    0xcdfead2e // [0xcdfead2e, function_selector]
    eq         // [true/false]
    updateJump // [updateHorseNumberProgramCounter, true/false]
    jumpi      // []
​
    updateJump:
        SET_NUMBER_OF_HORSES()
}
​
#define macro SET_NUMBER_OF_HORSES() = takes(0) returns(0){}
```

### Opcode: DUP1
An opcode is available to us which will help us achieve a cleaner and more gas efficient path to our goal, `DUP1`

![dup1-1](images/dup1-1.png)

DUP1 simply takes the top item of the stack, copies it and adds both items back to the stack. By executing this opcode directly after the first time we accessed the `calldata's` `function selector`, it would keep a copy of this selector for us to access, on the bottom of our stack. How does this look in our code?

```huff
#define macro MAIN() = takes(0) returns(0){
    0x00
    calldataload
    0xe0
    shr        // [function_selector]
​
    dup1       // [function_selector, function selector]
​
    0xcdfead2e // [0xcdfead2e, function_selector, function selector]
    eq         // [true/false, function selector]
    updateJump // [updateHorseNumberProgramCounter, true/false, function selector]
    jumpi      // [function selector]
​
    updateJump:
        SET_NUMBER_OF_HORSES()
}
​
#define macro SET_NUMBER_OF_HORSES() = takes(0) returns(0){}
```

We see resultingly that, if we don't jump to `updateJump`, our stack still retains the `function selector` that was passed with the received `calldata`.

Now that we have access to this function selector again, we're prepared to start handling calls to `readNumberOfHorses()`.

#### Function Dispatching to readNumberOfHorses

```huff
#define macro MAIN() = takes(0) returns(0){
    0x00
    calldataload
    0xe0
    shr        // [function_selector]
​
    dup1       // [function_selector, function_selector]
​
    0xcdfead2e // [0xcdfead2e, function_selector, function_selector]
    eq         // [true/false, function_selector]
    updateJump // [updateHorseNumberProgramCounter, true/false, function_selector]
    jumpi      // [function_selector]
​
    0xe026c017 // [0xe026c017, function_selector]
    eq         // [true/false]
    readJump   // [readHorseNumberProgramCounter, true/false]
    jumpi      // []
​
    updateJump:
        SET_NUMBER_OF_HORSES()
    readJump:
        GET_NUMBER_OF_HORSES()
}
​
#define macro SET_NUMBER_OF_HORSES() = takes(0) returns(0){}
#define macro GET_NUMBER_OF_HORSES() = takes(0) returns(0){}
```
We `PUSH` `0xe026c017` to the stack and compare it to our duplicated `function selector`. This time, if a match is found, we jump to the location of the new macro we created `GET_NUMBER_OF_HORSES`().

Notice how we didn't execute `DUP1` a second time. We've omitted it this time as we know we won't need to perform further checks.

Amazing, We have written a function dispatcher this is more gas efficient than Solidity's! Solidity's function dispatching process would have unnecessarily duplicated our `calldata` bytecode a second time - wasting gas!

Now,

```bash
$ huffc src/horseStoreV1/HorseStore.huff --bin-runtime
output: 5f3560e01c8063cdfead2e1461001a5763e026c0171461001b575b5b
```

Lets take it to the [evm.opcodes playground](https://www.evm.codes/playground).
Make note of the two distinct `JUMPDEST` codes at the bottom of the call list.

![testing-jumpdest-1](images/testing-jumpdest-1.png)

If we assure that the calldata we're passing begins with the updateHorseNumber function selector, things should be business as usual, until reach our first JUMPI code.

![testing-jumpdest-2](images/testing-jumpdest-2.png)

We can see our first `JUMPI` code pertains to one of the `JUMPDEST` codes at the bottom of our list of operations. Because we're passing JUMPI this location, and a 1 (which represents a matching selector), we would expect our next step to jump our execution to this location further in the code-bypassing the second check entirely.

![testing-jumpdest-3](images/testing-jumpdest-3.png)

### What Happens When We Don't "Jump"?

Our code won't just stop executing if no valid `JUMPDEST` is found, it'll continue to the next operation (which in our case happens to be a `JUMPDEST`).

We could easily imagine a scenario where `calldata` is sent to our contract, no `function selector` matches are found, and arbitrary code is executed when we don't intend!

We should protect against this by terminating the execution when no matches are found by our dispatcher. We can leverage the `REVERT` opcode to do this.

### Opcode: `REVERT`

![revert-1](images/revert-1.png)

The revert opcode takes two stack inputs, the **byte offset** and **byte size**. Both of these are used to return data from memory (like an error code) when the `REVERT` operation is executed. We haven't dealt with memory and have no errors so we won't worry about this, we'll simply pass 0s.

Our Huff contract with REVERT implemented should look something like this:

```huff
#define macro MAIN() = takes(0) returns(0){
    0x00
    calldataload
    0xe0
    shr        // [function_selector]
​
    dup1       // [function_selector, function_selector]
​
    0xcdfead2e // [0xcdfead2e, function_selector, function_selector]
    eq         // [true/false, function_selector]
    updateJump // [updateHorseNumberProgramCounter, true/false, function_selector]
    jumpi      // [function_selector]
​
    0xe026c017 // [0xe026c017, function_selector]
    eq         // [true/false]
    readJump   // [readHorseNumberProgramCounter, true/false]
    jumpi      // []
​
    0x00       // [0]
    0x00       // [0,0]
    revert     // []
​
    updateJump:
        SET_NUMBER_OF_HORSES()
    readJump:
        GET_NUMBER_OF_HORSES()
}
​
#define macro SET_NUMBER_OF_HORSES() = takes(0) returns(0){}
#define macro GET_NUMBER_OF_HORSES() = takes(0) returns(0){}
```
Now, if we head back to the [evm.codes playground](https://www.evm.codes/playground) with our new runtime bytecode (`huffc src/horseStoreV1/HorseStore.huff --bin-runtime`), we can send some garbage `calldata` and step through the operations to see how the contract responds.

![revert-2](images/revert-2.png)

### You don't need to hardcode those function selector

You may notice we're hardcoding our function selectors here and typically have to acquire them through a cast command. This can be tedious or impossible for large code bases.  
Huff allows us to define an interface and leverage `__FUNC_SIG` in order to calculate the function signature we need. An interface in Huff should look pretty familiar to anyone with knowledge of Solidity syntax.

```huff
/*Interface*/
#define function updateHorseNumber(uint256) nonpayable returns()
#define function readNumberOfHorses() view returns(uint256)
```

Now, instead of manually entering in each function signature in our contract, we can use `__FUNC_SIG` in combination with our interface. Putting it all together should look like this:

```huff
/*Interface*/
#define function updateHorseNumber(uint256) nonpayable returns()
#define function readNumberOfHorses() view returns(uint256)
​
#define macro MAIN() = takes(0) returns(0){
    0x00 calldataload 0xe0 shr                                  // [function_selector]
​
    // updateHorseNumber, 0xcdfead2e
    dup1 __FUNC_SIG(updateHorseNumber) eq updateJump jumpi      // [function_selector]
​
    // readNumberOfHorses, 0xe026c017
    __FUNC_SIG(readNumberOfHorses) eq readJump jumpi            // []
​
    0x00 0x00 revert
​
    updateJump:
        SET_NUMBER_OF_HORSES()
    readJump:
        GET_NUMBER_OF_HORSES()
}
​
#define macro SET_NUMBER_OF_HORSES() = takes(0) returns(0){}
#define macro GET_NUMBER_OF_HORSES() = takes(0) returns(0){}
```

By compiling our newly formatted code, we can easily confirm that the logic is unchanged.

```bash
$ huffc src/horseStoreV1/HorseStore.huff --bin-runtime
output: 5f3560e01c8063cdfead2e1461001d5763e026c0171461001e575f5ffd5b5b
```
### Storage

When we think of storage, we can think of it as a giant, persistent array. When a transaction's execution completes, storage remains and is not cleared.


In Solidity each variable is mapped to a storage slot sequentially as they are defined in the contract. It's important to note however:

* Constant Variables are not saved to storage

* Mappings and arrays are handled uniquely using a hashing algorithm to assign the storage locations of their contents. Specific details on this can be found in the [Ethereum Documentation](https://docs.soliditylang.org/en/latest/internals/layout_in_storage.html).

* Memory variables are not saved to storage

Now, 

```huff
#define macro SET_NUMBER_OF_HORSES() = takes(0) returns(0){
    // 1. Get the value to store from calldata
    // 2. Give numberOfHorses a storage slot
    // 3. Execute the SSTORE opcode
}
```

### Opcode: `SSTORE`

![sstore-1](images/sstore-1.png)

The stack inputs required are a **key** and a **value**

* **Key** - 32 byte key - this is **where** in storage our data will be saved

* **Value** - 32 byte value - this is **what** will be saved at our key's location in storage

Note as well that this opcode doesn't have any stack outputs. Executing this operation will pop the top two items off our stack and return nothing to it.

### Assigning Storage Slots

`numberOfHorses` variable requires a storage slot.
Fortunately, Huff makes working with storage slots a little bit easier through a convenient abstraction: `FREE_STORAGE_POINTER()`. `FREE_STORAGE_POINTER()` effectively works as a counter for available storage slots.

```huff
/*Interface*/
#define function updateHorseNumber(uint256) nonpayable returns()
#define function readNumberOfHorses() view returns(uint256)
​
#define constant NUMBER_OF_HORSES_STORAGE_SLOT = FREE_STORAGE_POINTER()
​
#define macro MAIN() = takes(0) returns(0){

...

```

What the line `#define constant NUMBER_OF_HORSES_STORAGE_SLOT = FREE_STORAGE_POINTER()` is doing is defining a particular storage slot to be used for this constant variable. `FREE_STORAGE_POINTER()` will return the next sequentially available storage slot, assigning our constant, in this case, to 0. The next time `FREE_STORAGE_POINTER()` is called it will assign 1.

This is exactly how Solidity handles things as well!

![free-storage-pointer-1](images/free-storage-pointer-1.png)

```huff
#define constant NUMBER_OF_HORSES_STORAGE_SLOT = FREE_STORAGE_POINTER()
```
Now, we're going to need to reference this storage slot in our `SET_NUMBER_OF_HORSES()` macro. The syntax for this is something new!

```huff
#define macro SET_NUMBER_OF_HORSES() = takes(0) returns(0){
    // 1. Get the value to store from calldata
    // 2. Give numberOfHorses a storage slot
    [NUMBER_OF_HORSES_STORAGE_SLOT]            // [0]
    // 3. Execute the SSTORE opcode
}
```
With our storage slot constant defined, we're now going to need the value we're storing, we are going to extract it from our `calldata`.

Our `calldata` looks like:

```bash
0xcdfead2e0000000000000000000000000000000000000000000000000000001
```
You can use `cast calldata "updateHorseNumber(uint256)" 1` to get this exact `calldata`

In this `calldata`, our function selector is represented by the first four bytes of the hex `0xe026c017`, the remaining digits of this hex string represent the data passed to our function. So, we need to determine two things:

1. How do we access the calldata we received from within our `SET_NUMBER_OF_HORSES()` macro?

2. How do we isolate the function parameters from our `calldata`?

Fortunate, the answer to both of these is effectively the same! We're going to use our friend `calldataload`. As before, you might remember, `calldataload` takes a single stack input - the bytes offset. This is going to allow us to control which section of the `calldata we're referencing. Let's look at this in code:

```huff
#define macro SET_NUMBER_OF_HORSES() = takes(0) returns(0){
    // get the opcode from calldata
    0x04                              // [4] - Pushing '4' to the stack to be used as our bytes offset
    calldataload                      // [value] - Takes bytes offset from the stack, adds calldata offset by bytes offset to the stack
    // Assign a storage slot
    [NUMBER_OF_HORSES_STORAGE_SLOT]   // [storage_slot, value]
    // Storage the value in storage at the given storage_slot
    sstore
    stop
}
```

All that remains once our function parameters have been isolated and the storage slot determined is to actually store the value. As seen above, this is easily done by calling the `sstore` opcode.

The sstore opcode takes 2 stack inputs, the storage slot key, and a value to store.

### Opcode: `STOP`
There is also `STOP` opcode added at the last, we add this to explicitly tell our contract to stop executing at this point. If we didn't the code would continue running, line by line which at best is a waste of gas and at worst can execute arbitrary code in our protocol causing unpredictable effects
>**_Note_**: The stop code does not revert, the transaction is considered successful.

Lets test this in [evm.codes playground](https://www.evm.codes/playground).  
Remember how to get your contracts bytecode: `huffc src/HorseStoreV1/HorseStore.huff --bin-runtime`

Paste the output into the playground's provided workspace and assure you've entered calldata which contains our valid function selector in the field to the bottom left. By stepping through each line of execution we can clearly trace what's happening with our function call.

Here's an example of valid calldata to set our number of horses to 7 and the call trace we can expect:

```bash 
0xcdfead2e0000000000000000000000000000000000000000000000000000000000000007
```
You can use `$ cast calldata "updateHorseNumber(uint256)" 7` to get this exact `calldata`

![testing-macro-evm-codes-1](images/testing-macro-evm-codes-1.png)

Look at the `STOP` opcode.  
Code doesn't know when you want it to start and stop, it'll keep running until the application runs out of code. The stop opcode affords a developer the power to explicitly tell the EVM 'We're done here, this execution is complete. This will prevent our code from continuing to run subsequent operations after completion our function call!

Now, `GET_NUMBER_OF_HORSES()`, for this macro we need:

1. Get the concerned storage slot

2. Load the value of that slot into memory

3. return

### Opcode: `SLOAD`

![sload-mstore-return-1](images/sload-mstore-return-1.png)

`SLOAD` opcode takes a single stack input - our key which points to the location of the storage slot we want to load from. This is a very gas intensive operation, be mindful!

The output we expect from this opcode is of course - the value stored at that location. It adds this to the top of our stack.

### Opcode: `RETURN`
![sload-mstore-return-2](images/sload-mstore-return-2.png)

`return` functions very similarly to `stop` in that is halts execution of our code. The difference here is that `return` is going to `return` requested data when it's executed. We can see in the above screenshot that return takes 2 stack inputs that allow us to define what data we want returned `offset` and `size`.

It's important to notes, however, that the `return` opcode returns data from memory, not storage. As an extra step, we need to load our data into memory first. To do this we'll be leveraging the `mstore` opcode.

### Opcode: MSTORE

![sload-mstore-return-3](images/sload-mstore-return-3.png)

`mstore` functions just like `sstore`, which we used previously, except this opcode is going to push to memory, no storage.

**Recall** that memory, can be considered effectively the same as storage, like a giant array, except memory is deleted after a transaction completes.

Therefore,

```huff
#define macro GET_NUMBER_OF_HORSES() = takes (0) returns (0) {
   [NUMBER_OF_HORSES_STORAGE_SLOT] // [KEY]
   sload                           // [VALUE]
}
```

Storing this to memory...

```huff
#define macro GET_NUMBER_OF_HORSES() = takes (0) returns (0) {
   [NUMBER_OF_HORSES_STORAGE_SLOT] // [KEY]
   sload                           // [VALUE]
   0x00                            // [0, VALUE]
   mstore                          // [] / Memory: [VALUE]
}
```
Because we don't have anything in memory, we can just `PUSH0` to our stack for this required input.

*Offset*, in this case, can be thought of like 'the index of memory', but it represents the bytes offset of the data we're intending to pull from memory.

You'll notice that our stack is empty after executing our `mstore` operation. This is where things can get tricky while working with Assembly and Huff. Our data structures can become difficult to keep track of when they scale. While our stack may be empty, we now have our value contained in memory.

When working with lots of data, it can be troublesome to keep track of 'what's in the stack?', 'what's in memory?', 'what's in storage?'. This is precisely why people choose to program in abstracted languages like Solidity.

Alright, now that we have our data in memory - we need to `return` it, with the return opcode.

Return takes an `offset` and a `size`. The `offset` is our 'index in memory`, 0x00 (0) in our case. And the size of our return data is going to be 0x20 (32 bytes). Our macro should look like this now:

```huff
#define macro GET_NUMBER_OF_HORSES() = takes (0) returns (0) {
   [NUMBER_OF_HORSES_LOCATION] // [KEY]
   sload                           // [VALUE]
   0x00                            // [0, VALUE]
   mstore                          // [] / Memory: [VALUE]
   0x20                            // [0x20] / Memory: [VALUE]
   0x00                            // [0x20, 0x00] / Memory: [VALUE]
   return                          // [] / Memory: []
}
```

Alright, this is going to return our requested data from memory and **exit the current context successfully**

Here we go again,

```bash
$ huffc src/horseStoreV1/HorseStore.huff --bin-runtime
output: 5f3560e01c8063cdfead2e1461001b578063e026c01714610022575b6004355f55005b5f545f5260205ff3
```
Take this to the [playground](https://www.evm.codes/playground) 

and you can derive the `calldata` by `cast calldata "readNumberOfHorses()"`

Your contract state should look something like this if you've stepped through the `updateNumberOfHorses` execution (using 7 as a passed parameter):

![testing-in-evm-codes1](images/testing-in-evm-codes1.png)

Proceeding further, looking at the opcodes added to our contract following our readNumberOfHorses() jump destination (JUMPDEST) we should see:

1. PUSH0 - pushes our desired storage slot to the top of the stack for reference - in our case 0

2. SLOAD - loads data from the storage slot on the top of the stack

3. PUSH0 - the bytes offset that we wish to apply to the data being loaded - in our case 0

4. MSTORE - loads into memory the data from SLOAD with the requested bytes offset

5. PUSH1 - pushes the number of bytes we desire to be accessed from memory to the top of the stack - in our case we're passing '20' or '0x20' - this is the hex value for 32 bytes, the entirety of data in our storage slot

6. PUSH0 - bytes offset of data accessed from memory, or where to begin reading from the data string - again in our case this is zero to capture everything

7. RETURN - returns the data from memory beginning at the offset on the top of the stack, the size of this data string is determined by our second item in the stack (32 bytes)

![testing-in-evm-codes2](images/testing-in-evm-codes2.png)

## Recap

This is how the EVM and Opcodes plays `under the hood`.

### Function Dispatching
No matter the language you're writing your smart contract in(Solidity, Huff, Vyper..) they all start with a `Function Dispatcher`

A `function dispatcher` is a section of code which is responsible for checking the `function selectors` of passed `calldata` and routing the call to the appropriate logic associate with the `function selector`.

### Opcodes

In addition to working with `function dispatchers`, It is also shown, how to manage storage slots via Huff's `FREE_STORAGE_POINTER()`! And there are many opcodes and they're uses:

* `PUSH#` - Adds items to the stack with # being representative of the number of bytes being pushed.

* `CALLDATALOAD` - loads received calldata into the stack for reference.

* `SSTORE` - saves values to storage

* `SLOAD` - loads into the stack, values from storage

* `MSTORE` - add values to memory

* `JUMPI` - routes code executing to a particular section of logic based on a conditional.

* `STOP` - ends execution successfully

* `REVERT` - ends execution with error, unsuccessfully

Check out the [Huff Documentation](https://docs.huff.sh/)

---

## Differential Testing

If we decide to write the Smart contract in huff, we should be certain that our code is doing the same as we'd expect in Solidity. There's a great way to examine the accuracy of our Huff implementation via the use of `Differential Tests/Differential Fuzzing`

We can start by creating a new folder within our project's `test` directory. Name it `V1` and create a file within named `Base_TestV1.t.sol`. This test file will actually house all the tests for both our Huff and Solidity implementations.
We accomplish this by having our Huff and Solidity versions of our tests inherit `Base_TestV1`. This will assure that both versions of our tests are exactly the same.

Take a look at the `Base_TestV1`:

```solidity
// SPDX-License-Identifier: MIT
​
pragma solidity 0.8.20;
​
import {HorseStore} from "../../src/HorseStore.sol"
import {Test, console2} from "forge-std/Test.sol"
​
abstract contract Base_TestV1 is Test {
    HorseStore public horseStore
​
    function setUp() public virtual {
        horseStore = new HorseStore();
    }
​
    function  testReadValue() public {
        uint256 initialValue = horseStore.readNumberOfHorses();
        assertEq(initialValue, 0);
    }
}
```
This looks familiar, with some changes.  
Firstly, notice that the test contract is `abstract`, this means Solidity and Huff tests will need to inherit this contract for it to actually run. And `setUp()` function has been marked as `virtual` as Huff and Solidity test implementations will need to override this function.

Create a new named `HorseStoreSolc.t.sol` in the same folder and put this `Base_TestV1` to work.

```solidity
pragma solidity 0.8.20;
​
import {Base_TestV1} from "./BaseTest_V1.t.sol"
​
contract HorseStoreSolc is Base_TestV1 {}
```

Running `forge test` should run the tests successfully. This file pertains to our Solidity implementation. Create a new file named `HorseStoreHuff.t.sol`, in the same folder, and let's see what the Huff version looks like:  

## Setting up Huff in Foundry

In order to deploying a Huff contract using Foundry, we can use the [Huff Foundry Extension](https://github.com/huff-language/foundry-huff).

```bash
forge install huff-language/foundry-huff --no-commit
```

This library can assist us in deploying our Huff contracts using Foundry.

Behind the scenes, what this library does, is any time we deploy a Huff smart contract, the framework basically runs huffc to compile things into a file, which then has it's binary read from it for deployment. A product of this is our Foundry Framework needs to have FFI enabled to allow it to write new files. We can enable this by adding ffi = true to our foundry.toml.

Find more information on FFI [here](https://book.getfoundry.sh/cheatcodes/ffi).

>**_Note_**: Enabling FFI gives Foundry some pretty pervasive accesses include access to your shell and the ability to read and write from disk. Be very aware of this and use FFI with care.

Additionally, in `foundry.toml`

```toml
remappings = ['foundry-huff/=lib/foundry-huff/src']
```
Now, Making changes to `HorseStoreHuff.t.sol`:

looks at the `imports`, use of `HuffDeployer` and `setUp` is `override`
```solidity
// SPDX-License-Identifier: MIT
pragma solidity 0.8.20;
​
import {Base_TestV1, HorseStore} from "./Base_TestV1.t.sol";
import {HuffDeployer} from "foundry-huff/HuffDeployer.sol";
​
contract HorseStoreHuff is Base_TestV1{
    string public constant HORSE_STORE_HUFF_LOCATION = "horseStoreV1/horsestore";
    function setUp() public override {
        HorseStore horsestore = HorseStore(HuffDeployer.config().deploy(HORSE_STORE_HUFF_LOCATION));
    }
}
```

>**_Note_**: The file path we're passing our `HuffDeployer.config().deploy()` function has slightly unusual syntax. The framework assumes everything is in an `src` folder and doesn't require a file extension, only the file name.


We're set up to run two suites of tests `HorseStoreHuff` and `HorseStoreSolc`. Both of these will run over every test we add to our `Base_TestV1.t.sol`.
Hit the enter with `forge test` and you can see each test run two times as asbtract contract is inherited by both the test files.

There is a **new command** `forge test --match-path *huff*` this will run only our Huff test suite, allowing us to narrow down the focus of our debugging. 

You may run into an error such as `EvmError: NotActivated`. This is typically seen due to forge testing defaulting to `Paris` as an EVM version. by adding `evm_version = shanghai` to our `foundry.toml` this error should resolve!

### Foundry Op Code Debugger

Often when coding in a low level language like Assembly or Huff it can be difficult to pinpoint where things are going wrong when errors are received. Foundry, fortunately, has a built in debugger we can use!

Try the command:
```bash
$ forge test --debug testReadHuffValue
```
This should launch Foundry's debugger.

The trickiest part of the debugger could easily be navigation to the correct pieces of code. Foundry itself has a bunch of operations executing as a product of running its test suites, this muddies the waters a little bit in debugger.

Foundry's debugger allows us to step through execution opcode by opcode very similarly to how the evm.codes playground works! You should Play with it for sometime.

Now, adding the new test in `Base_TestV1.t.sol` should look like this now:

```solidity
// SPDX-License-Identifier:MIT
​
pragma solidity 0.8.20;
​
import {HorseStore} from "../../src/horseStoreV1/HorseStore.sol";
import {Test, console2} from "forge-std/Test.sol";
​
abstract contract Base_TestV1 is Test{
    HorseStore public horseStore;
​
    function setUp() public virtual {
        horseStore = new HorseStore();
    }
​
    function testReadValue() public {
        uint256 initialValue = horseStore.readNumberOfHorses();
        assertEq(initialValue, 0);
    }
​
    function testWriteValue() public {
        uint256 numberOfHorses = 777;
        horseStore.updateHorseNumber(numberOfHorses);
        assertEq(horseStore.readNumberOfHorses(), numberOfHorses);
    }
}
```

Run `forge test --debug testWriteValue` and see how it looks in the debugger. 

Look for the flag so you don't get lost, here the flag i mean that 777, however this 777 will be see innhex in stack, therefore:

```bash
$ cast to-base 777 hex
output: 0x309
```

With the above, we can see that `0x309` should be expected to pop up as we walk through the opcode execution in our debugger, and indeed it does.

![foundry-opcode-debugger1](images/foundry-opcode-debugger1.png)

I can't encourage you enough to practice and experiment with this debugger. Being able to read through opcode executions will be an invaluable low level skill for those serious about a deep understanding of the EVM.

Lets modify the `Base_TestV1.t.sol` to fuzz test:

```solidity
function testWriteValue(uint256 numberOfHorses) public {
    horseStore.updateHorseNumber(numberOfHorses);
    assertEq(horseStore.readNumberOfHorses(), numberOfHorses);
}
```
Run `forge test`!

## Risks of Low Level Code
Working with opcodes is POWERFUL, but as cliche as it is - with great power, comes great responsibility. Breaking the functionality of code written in such a low level is very easy.  

Any of `PUSH` opcodes, even if off by a single digit will cause things to likely fail, the precision of capturing the correct offset, or referencing the correct storage slots is paramount when writing in low level code. Its for this reason that if you choose to write in something low level like Assembly or Huff, you should back up you logic with robust fuzz testing and even formal verification tests to assure your Huff implementation acts precisely how it should.

---

# HorseStoreV2

## Setting Up

```bash
$ forge install openzeppelin/openzeppelin-contracts@v5.0.1 
```
Create a `HorseStoreV2` folder within your src folder. This is where HorseStore.sol will reside! Here's the contract for reference:

<details>
<summary>HorseStore.sol</summary>

```solidity
// SPDX-License-Identifier: GPL-3.0-only
pragma solidity 0.8.20;
​
import {ERC721Enumerable, ERC721} from "@openzeppelin/contracts/token/ERC721/extensions/ERC721Enumerable.sol";
import {IHorseStore} from "./IHorseStore.sol";
​
/* 
 * @title HorseStore
 * @author equestrian_lover_420
 * @notice An NFT that represents a horse. Horses should be fed daily to keep happy, ideally several times a day. 
 */
contract HorseStore is IHorseStore, ERC721Enumerable {
    string constant NFT_NAME = "HorseStore";
    string constant NFT_SYMBOL = "HS";
    uint256 public constant HORSE_HAPPY_IF_FED_WITHIN = 1 days;
​
    mapping(uint256 id => uint256 lastFedTimeStamp) public horseIdToFedTimeStamp;
​
    constructor() ERC721(NFT_NAME, NFT_SYMBOL) {}
​
    /*
     * @notice allows anyone to mint their own horse NFT. 
     */
    function mintHorse() external {
        _safeMint(msg.sender, totalSupply());
    }
​
    /* 
     * @param horseId the id of the horse to feed
     * @notice allows anyone to feed anyone else's horse. 
     * 
     * @audit-medium: Feeding unminted horeses is currently allowed! 
     */
    function feedHorse(uint256 horseId) external {
        horseIdToFedTimeStamp[horseId] = block.timestamp;
    }
​
    /*
     * @param horseId the id of the horse to check
     * @return true if the horse is happy, false otherwise
     * @notice a horse is happy IFF it has been fed within the last HORSE_HAPPY_IF_FED_WITHIN seconds
     */
    function isHappyHorse(uint256 horseId) external view returns (bool) {
        if (horseIdToFedTimeStamp[horseId] <= block.timestamp - HORSE_HAPPY_IF_FED_WITHIN) {
            return false;
        }
        return true;
    }
}
```
</details>

You should also add an interface `IHorseStore.sol` to this folder:

<details>
<summary>IHorseStore.sol</summary>

```solidity
    // SPDX-License-Identifier: GPL-3.0-only
    pragma solidity 0.8.20;
​
    import {IERC721Enumerable} from "@openzeppelin/contracts/token/ERC721/extensions/IERC721Enumerable.sol";
​
    /* 
    * @title IHorseStore
    * @author equestrian_lover_420
    */
    interface IHorseStore is IERC721Enumerable {
        function mintHorse() external;
​
        function feedHorse(uint256 horseId) external;
​
        function isHappyHorse(uint256 horseId) external view returns (bool);
    }
```
</details>

Remappings to be included in `foundry.toml`.

```toml
remappings = [
    'foundry-huff/=lib/foundry-huff/src/',
    '@openzeppelin/=lib/openzeppelin-contracts/',
]
```
You can `forge build` now.

### HorseStoreV2

We have some imports:
```solidity
import {ERC721Enumerable, ERC721} from "@openzeppelin/contracts/token/ERC721/extensions/ERC721Enumerable.sol";
```

and we also have a mapping in play:

```solidity
mapping(uint256 id => uint256 lastFedTimeStamp) public horseIdToFedTimeStamp;
```

Ultimately however all this contract allows a user to do is to mint a horse NFT via the `mintHorse()` function, feed a horse via `feedHorse()` (this function just updates a mapping) and check if a horse is happy via `isHappyHorse()`.

**The other files (except `HorseStore.huff`) for V2 are simple to write, let's just focus on Huff implementation**

Now then, 

we need to define our `MAIN()` macro as our entry point.

```js
#define macro MAIN() = takes (0) returns (0) {
​
}
```
>**_Protip_**: With a little deeper understanding of opcodes now, we can further highlight what `takes (0)` `returns (0)` is doing. These values are what we are taking off the stack and returning to the stack if we wanted our contract to do anything like this, this is where it would happen!

As previously did:

```js
#define macro MAIN() = takes (0) returns (0){
    0x00 calldataload 0xE0 shr      //  [function_selector]
}
```

What else?

ahh, we need the function selection of each functions and compare the calldata first 4 bytes:

* `mintHorse()`

* `feedHorse()`

* `isHappyHorse()`

**Here is something new**,  
There are all of our functions, BUT - we also have public variables, `horseIdToFedTimeStamp(uint256 horseId)` and `HORSE_HAPPY_IF_FED_WITHIN`. It's interesting to note that Solidity, on the back end, effectively creates a getter function for any public variables that are declared. So we're going to need a function selector for that too!

* `mintHorse()`

* `feedHorse()`

* `isHappyHorse()`

* `horseIdToFedTimeStamp(uint256 horseId)`

* `HORSE_HAPPY_IF_FED_WITHIN`

Adding these to function dispatcher, just like previously

```js
/* HorseStore Interface */
#define function mintHorse() nonpayable returns()
#define function feedHorse(uint256) nonpayable returns()
#define function isHappyHorse(uint256) view returns(bool)
#define function horseIdToFedTimeStamp(uint256) view returns(uint256)
#define function HORSE_HAPPY_IF_FED_WITHIN() view returns(uint256)
​
#define macro MAIN() = takes (0) returns (0){
    0x00 calldataload 0xE0 shr      //  [function_selector]
​
    dup1 __FUNC_SIG(mintHorse) eq mintHorse jumpi
    dup1 __FUNC_SIG(feedHorse) eq feedHorse jumpi
    dup1 __FUNC_SIG(isHappyHorse) eq isHappyHorse jumpi
    dup1 __FUNC_SIG(horseIdToFedTimeStamp) eq horseIdToFedTimeStamp jumpi
    dup1 __FUNC_SIG(HORSE_HAPPY_IF_FED_WITHIN) eq horseHappyFedWithin jumpi
​
    mintHorse:
        MINT_HORSE()
    feedHorse:
        FEED_HORSE()
    isHappyHorse:
        IS_HAPPY_HORSE()
    horseIdToFedTimeStamp:
        HORSE_ID_TO_FED_TIMESTAMP()
    horseHappyFedWithin:
        HORSE_HAPPY_FED_WITHIN()
}
```
As you can see, this is all the same as `HorseStoreV1`, it's just dialed up a bit. We've created an interface which references all functions and added the checks for each of their `function signatures` vs the received `calldata` of `MAIN macro`.

Finally, we've set up jump destinations which will be jumped to when a match is found with one of `function selectors`! Each of these jump destinations pertains to a specific `macro`.

#### feedHorse Macro

solidity implementation:
```solidity
function feedHorse(uint256 horseId) external {
    horseIdToFedTimeStamp[horseId] = block.timestamp;
}

```

**Here is something new** & **Amazing**

`timestamps` and `mappings`! 

Fortunately there's an opcode that does just this `TIMESTAMP`.

![feedhorse_macro1](images/feedhorse_macro1.png)

So, the function takes a `uint256 horseId`, we're going to want to add this to our stack as well. We know how to do this with the opcode `calldataload`, which takes an offset, then adds 32 bytes of calldata from the offset to our stack.

```js
#define macro FEED_HORSE() = takes(0) returns (0) {
    timestamp          // [timestamp]
    0x04 calldataload  //[horseId, timestamp]
}
```
Whats next? Think of what a mapping is. We're going to need to sstore, timestamp to horseId key.

Now's a good time to go back and reference the Solidity Documentation. We should be reminded that mappings are handled using a very specific algorithm.

![mappings-and-arrays-in-evm-huff1](images/mappings-and-arrays-in-evm-huff1.png)

## Huffmate

Now, you really don't want to write out the `keccak256` algorithm every time access a mapping. Fortunately, most people don't and a convenient tool has been created to help out, [Huffmate](https://github.com/huff-language/huffmate).

What is useful to us here from this `Huffmate` is:

* [ERC721.huff](https://github.com/huff-language/huffmate/blob/main/src/tokens/ERC721.huff) for NFT implementation

* [Hashmap.huff](https://github.com/huff-language/huffmate/blob/main/src/data-structures/Hashmap.huff) - this outlines how solidity handles mappings or hashmaps under the hood. 

```bash
$ forge install huff-language/huffmate 
```

Now we can import the Hashmap.huff contract into `HorseStore.huff` with a Huff import statement:

```js
/* Imports */
#include "../../lib/huffmate/src/data-structures/Hashmap.huff"
```

This will allow us to avoid the messy algorithm while working with mappings in storage. But for any variable in storage, it still needs an assiged storage slot. We do this by defining a storage slot constant for this timestamp

```js
#define constant HORSE_FED_TIMESTAMP_LOCATION = FREE_STORAGE_POINTER()

```

As we know, the mapping itself needs a location, but the elements within the mapping are stored at locations determined by using the hashing algorithm.

Now we can access this variable to add this storage slot location to stack.The feedHorse macro looks like this now:
```js
#define function FEED_HORSE() = takes (0) returns (0) {
    timestamp                       // [timestamp]
    0x04 calldataload               //[horseId, timestamp]
    [HORSE_FED_TIMESTAMP_LOCATION]  // [HORSE_FED_TIMESTAMP_LOCATION, horseId, timestamp]
}
```
So what the code is saying is - *At mapping location HORSE_FED_TIMESTAMP_LOCATION, update index horseId with this timestamp*.

This can be achieved byy using a macro of `Hashmap.huff` called `STORE_ELEMENT_FROM_KEYS`

```js
#define macro STORE_ELEMENT_FROM_KEYS(mem_ptr) = takes (3) returns (0){
    //input stack: [key1, key2, value]
    GET_SLOT_FROM_KEYS(<mem_ptr>)     // [slot, value]
    sstore                            // []
}
​
#define macro GET_SLOT_FROM_KEY(mem_ptr) = takes (2) returns (1) {
    //input stack: [slot, key]
    // Load data into memory
    <mem_ptr> 0x20 add // [<mem_ptr> +32, slot, key]
    mstore             // [key]
    <mem_ptr>          // [<mem_ptr>, key]
    mstore             // []
​
    // Hash the data, generating a slot
    0x40        // [64]
    <mem_ptr>   // [<mem_ptr>, 64]
    sha3        // [slot]
}
```
Above we can see what the macros from Hashmap.huff are actually doing. We're taking the `mapping location` and `key value` and hashing them to generate a slot for the data we want to store.

Using this `STORE_ELEMENT_FROM_KEYS()` macro within `FEED_HORSE()` macro like so - we're passing it `0x00` as a free memory pointer in this example.

```js
#define function FEED_HORSE() = takes (0) returns (0) {
    timestamp                       // [timestamp]
    0x04 calldataload               //[horseId, timestamp]
    [HORSE_FED_TIMESTAMP_LOCATION]  // [HORSE_FED_TIMESTAMP_LOCATION, horseId, timestamp]
    STORE_ELEMENT_FROM_KEYS(0x00)   // []
}
```
Current State of Huff implementation:

<details>
<summary>HorseStoreV2.huff</summary>

```js
/* HorseStore Interface */
#define function mintHorse() nonpayable returns()
#define function feedHorse(uint256) nonpayable returns()
#define function isHappyHorse(uint256) view returns(bool)
#define function horseIdToFedTimeStamp(uint256) view returns(uint256)
#define function HORSE_HAPPY_IF_FED_WITHIN() view returns(uint256)
​
#define constant HORSE_FED_TIMESTAMP_LOCATION = FREE_STORAGE_POINTER()
​
#define function FEED_HORSE() = takes (0) returns (0) {
    timestamp                       // [timestamp]
    0x04 calldataload               //[horseId, timestamp]
    [HORSE_FED_TIMESTAMP_LOCATION]  // [HORSE_FED_TIMESTAMP_LOCATION, horseId, timestamp]
    STORE_ELEMENT_FROM_KEYS(0x00)   // []
}
​
#define macro MAIN() = takes (0) returns (0){
    0x00 calldataload 0xE0 shr      //  [function_selector]
​
    dup1 __FUNC_SIG(mintHorse) eq mintHorse jumpi
    dup1 __FUNC_SIG(feedHorse) eq feedHorse jumpi
    dup1 __FUNC_SIG(isHappyHorse) eq isHappyHorse jumpi
    dup1 __FUNC_SIG(horseIdToFedTimeStamp) eq horseIdToFedTimeStamp jumpi
    dup1 __FUNC_SIG(HORSE_HAPPY_IF_FED_WITHIN) eq horseHappyFedWithin jumpi
​
    mintHorse:
        MINT_HORSE()
    feedHorse:
        FEED_HORSE()
    isHappyHorse:
        IS_HAPPY_HORSE()
    horseIdToFedTimeStamp:
        HORSE_ID_TO_FED_TIMESTAMP()
    horseHappyFedWithin:
        HORSE_HAPPY_FED_WITHIN()
}
```
</details>

#### horseIdToFedTimeStamp

```js
horseIdToFedTimeStamp:
        GET_HORSE_FED_TIMESTAMP()
```

```js
#define macro GET_HORSE_FED_TIMESTAMP() = takes (0) returns (0) {
    0x04 calldataload                // [horseId]
    [HORSE_FED_TIMESTAMP_LOCATION]   // [HORSE_FED_TIMESTAMP_LOCATION, horseId]
    LOAD_ELEMENT_FROM_KEYS(0x00)     // [horseFedTimestamp]
​
    0x00 mstore                      // []    // Memory: [0x00: horseFedTimestamp]
    0x20 0x00 return                 // []
}
```
So, what's this macro doing?

We're first getting the `horseId` from calldata via `calldataload` at the `0x04` offset. We then add the `HORSE_FED_TIMESTAMP_LOCATION` storage slot onto stack.

Next, it uses another` Hashmap.huff` macro `LOAD_ELEMENT_FROM_KEYS`. This functions much like the reverse of previous `STORE_ELEMENT_FROM_KEYS` in that we are taking the location of the mapping (`HORSE_FED_TIMESTAMP_LOCATION`) and passing it horseId key. The macro is then returning to stack the appropriate data mapped to that key - `horseFedTimestamp`.

With our data on our stack, we then need to store it in memory in order for it to be returned. So we call `mstore` at an offset of `0x00` then we execute: `0x20 0x00 return`

`0x20 0x00 return` is a syntax you'll see commonly. It's saying - **return 32 bytes, starting at offset 0x00 from memory**.

#### isHappyHorse

This macro can be little complicated compared to previous functions, look at the function in solidity yourself:

```solidity
function isHappyHorse(uint256 horseId) external view returns (bool) {
    if (horseIdToFedTimeStamp[horseId] <= block.timestamp - HORSE_HAPPY_IF_FED_WITHIN){
        return false;
    }
    return true;
}
```
There are conditionals and comparisons galore!  

The start shouldn't be too complicated, we're going to need the parameter being passed (horseId from `calldata`), and we use this to load the horseFedTimestamp, just like in the `GET_HORSE_FED_TIMESTAMP()` macro. We also need the current timestamp to calculate the value we're comparing.

```js
#define macro IS_HAPPY_HORSE() = takes (0) returns (0) {
    0x04 calldataload                // [horseId]
    [HORSE_FED_TIMESTAMP_LOCATION]   // [HORSE_FED_TIMESTAMP_LOCATION. horseId]
    LOAD_ELEMENT_FROM_KEYS(0x00)     // [horseFedTimestamp]
    timestamp                        // [timestamp, horseFedTimestamp]
}
```

In order to retain some items on the stack before next operations we're going to execute two `dup2`s. We'll then call sub in order to subtract `horseFedTimestamp` from the current `timestamp`.

```js
#define macro IS_HAPPY_HORSE() = takes (0) returns (0) {
    0x04 calldataload                // [horseId]
    [HORSE_FED_TIMESTAMP_LOCATION]   // [HORSE_FED_TIMESTAMP_LOCATION. horseId]
    LOAD_ELEMENT_FROM_KEYS(0x00)     // [horseFedTimestamp]
    timestamp                        // [timestamp, horseFedTimestamp]
    dup2 dup2                        // [timestamp, horseFedTimestamp, timestamp, horseFedTimestamp]
    sub                              // [timestamp - horseFedTimestamp, timestamp, horseFedTimestamp]
}
```
Now, what are we comparing `timestamp - horseFedTimestamp` to? The Solidity contract has a true constant which defines how long a horse can go without being fed before not being happy.
```solidity
uint256 public constant HORSE_HAPPY_IF_FED_WITHIN = 1 days;
```
Let's define this in our Huff contract. For convenience, `1 days` in hex is `0x0000000000000000000000000000000000000000000000000000000000015180`.

You can use `chisel` to get this just write `1 days` in `chisel` terminal

![chisel1](images/chisel1.png)

```js
#define constant HORSE_HAPPY_IF_FED_WITHIN_CONST = 0x0000000000000000000000000000000000000000000000000000000000015180
```

Let's add this constant to stack, in macro and finally compare previous calculation to it using the `gt` opcode. This will perform a greater than comparison taking top two items on the stack as inputs.

```js
#define macro IS_HAPPY_HORSE() = takes (0) returns (0) {
    0x04 calldataload                 // [horseId]
    [HORSE_FED_TIMESTAMP_LOCATION]    // [HORSE_FED_TIMESTAMP_LOCATION. horseId]
    LOAD_ELEMENT_FROM_KEYS(0x00)      // [horseFedTimestamp]
    timestamp                         // [timestamp, horseFedTimestamp]
    dup2 dup2                         // [timestamp, horseFedTimestamp, timestamp, horseFedTimestamp]
    sub                               // [timestamp - horseFedTimestamp, timestamp, horseFedTimestamp]
    [HORSE_HAPPY_IF_FED_WITHIN_CONST] // [HORSE_HAPPY_IF_FED_WITHIN_CONST, timestamp - horseFedTimestamp, timestamp, horseFedTimestamp]
    gt                                // [horse_has_been_fed_within_1_day, timestamp, horseFedTimestamp]
}
```

How are things handled from this gt comparison?

```js
   gt                                // [horse_has_been_fed_within_1_day, timestamp, horseFedTimestamp]
    start_return_true jumpi           // [timestamp, horseFedTimestamp]
    eq                                // [timestamp == horseFedTimestamp]
    start_return jump                 // [timestamp == horseFedTimestamp]
​
    start_return_true:
    0x01                              // [0x01, timestamp, horseFedTimestamp]
​
    start_return:                     // [timestamp == horseFedTimestamp] <-- only if `gt` returns false!
    0x00 mstore
    0x20 0x00 return
```

We start with the bool `horse_has_been_fed_within_1_day` on the top of stack, if this is true, we jump to `start_return_true` and push `0x01` to stack (this is ultimately return value saying `IS_HAPPY_HORSE == True`). Execution then continues by storing `0x01` in memory and returning this as our function's result.

If the bool `horse_has_been_fed_within_1_day` is false (or 0) we know the horse hasn't been bed in less than 1 day, we then check to see if the horse was fed at exactly 1 day with the `eq` opcode. When then do a hard jump to `start_return`.

The `start_return` jump destination continues execution by storing the top item of stack into memory and returning 32 bytes of that item. The item returned is going to be `0x01` or `0x00` depending on if the horse was fed at exactly 1 day.

Till now,

<details>
<summary>HorseStoreV2.huff</details>

```js
/* HorseStore Interface */
#define function mintHorse() nonpayable returns()
#define function feedHorse(uint256) nonpayable returns()
#define function isHappyHorse(uint256) view returns(bool)
#define function horseIdToFedTimeStamp(uint256) view returns(uint256)
#define function HORSE_HAPPY_IF_FED_WITHIN() view returns(uint256)
​
#define constant HORSE_FED_TIMESTAMP_LOCATION = FREE_STORAGE_POINTER()
#define constant HORSE_HAPPY_IF_FED_WITHIN_CONST = 0x0000000000000000000000000000000000000000000000000000000000015180
​
#define macro IS_HAPPY_HORSE() = takes (0) returns (0) {
    0x04 calldataload                 // [horseId]
    [HORSE_FED_TIMESTAMP_LOCATION]    // [HORSE_FED_TIMESTAMP_LOCATION. horseId]
    LOAD_ELEMENT_FROM_KEYS(0x00)      // [horseFedTimestamp]
    timestamp                         // [timestamp, horseFedTimestamp]
    dup2 dup2                         // [timestamp, horseFedTimestamp, timestamp, horseFedTimestamp]
    sub                               // [timestamp - horseFedTimestamp, timestamp, horseFedTimestamp]
    [HORSE_HAPPY_IF_FED_WITHIN_CONST] // [HORSE_HAPPY_IF_FED_WITHIN_CONST, timestamp - horseFedTimestamp, timestamp, horseFedTimestamp]
    gt                                // [horse_has_been_fed_within_1_day, timestamp, horseFedTimestamp]
    start_return_true jumpi           // [timestamp, horseFedTimestamp]
    eq                                // [timestamp == horseFedTimestamp]
    start_return jump                 // [timestamp == horseFedTimestamp]
​
    start_return_true:
    0x01                              // [0x01, timestamp, horseFedTimestamp]
​
    start_return:                     // [timestamp == horseFedTimestamp] <-- only if `gt` returns false!
    0x00 mstore
    0x20 0x00 return
}
​
#define function FEED_HORSE() = takes (0) returns (0) {
    timestamp                       // [timestamp]
    0x04 calldataload               //[horseId, timestamp]
    [HORSE_FED_TIMESTAMP_LOCATION]  // [HORSE_FED_TIMESTAMP_LOCATION, horseId, timestamp]
    STORE_ELEMENT_FROM_KEYS(0x00)   // []
}
​
#define macro GET_HORSE_FED_TIMESTAMP() = takes (0) returns (0) {
    0x04 calldataload                // [horseId]
    [HORSE_FED_TIMESTAMP_LOCATION]   // [HORSE_FED_TIMESTAMP_LOCATION, horseId]
    LOAD_ELEMENT_FROM_KEYS(0x00)     // [horseFedTimestamp]
​
    0x00 mstore                      // []    // Memory: [0x00: horseFedTimestamp]
    0x20 0x00 return                 // []
}
​
#define macro MAIN() = takes (0) returns (0){
    0x00 calldataload 0xE0 shr      //  [function_selector]
​
    dup1 __FUNC_SIG(mintHorse) eq mintHorse jumpi
    dup1 __FUNC_SIG(feedHorse) eq feedHorse jumpi
    dup1 __FUNC_SIG(isHappyHorse) eq isHappyHorse jumpi
    dup1 __FUNC_SIG(horseIdToFedTimeStamp) eq horseIdToFedTimeStamp jumpi
    dup1 __FUNC_SIG(HORSE_HAPPY_IF_FED_WITHIN) eq horseHappyFedWithin jumpi
​
    mintHorse:
        MINT_HORSE()
    feedHorse:
        FEED_HORSE()
    isHappyHorse:
        IS_HAPPY_HORSE()
    horseIdToFedTimeStamp:
        GET_HORSE_FED_TIMESTAMP()
    horseHappyFedWithin:
        HORSE_HAPPY_FED_WITHIN()
}
```
</details>

#### HORSE_HAPPY_IF_FED_WITHIN_CONST

This is simple.

```js
#define macro HORSE_HAPPY_IF_FED_WITHIN_CONST() = takes(0) returns(0) {
    [HORSE_HAPPY_IF_FED_WITHIN_CONST]     // [0x0000000000000000000000000000000000000000000000000000000000015180]
    0x00 mstore                           // []  // Memory: [0x00: 0x0000000000000000000000000000000000000000000000000000000000015180]
    0x20 0x00 return                      // []
}
```
#### mintHorse, totalSupply and using Huffmate

**Here is something new** 

The minting and the constructor.  

```solidity
function mintHorse() external {
    _safeMint(msg.sender, totalSupply());
}
```
Working with `ERC721`'s in Huff isn't perfect, there are a few issues, so rather than importing directly, we can just copy some specific sections of the `Huffmate` libraries to get us set up for `ERC721s`.

so the contract should look like this now:

<details>
<summary>HorseStoreV2.huff</summary>

```js
/* Imports */
#include "../../lib/huffmate/src/data-structures/Hashmap.huff"
#include "../../lib/huffmate/src/utils/CommonErrors.huff"
​
/* HorseStore Interface */
#define function mintHorse() nonpayable returns ()
#define function feedHorse(uint256) nonpayable returns ()
#define function isHappyHorse(uint256) view returns (bool)
#define function horseIdToFedTimeStamp(uint256) view returns (uint256)
#define function HORSE_HAPPY_IF_FED_WITHIN() view returns (uint256)
​
/* ERC721 Interface */
#define function name() nonpayable returns (string)
#define function symbol() nonpayable returns (string)
#define function tokenURI(uint256) nonpayable returns (string)
​
#define function transfer(address,uint256) nonpayable returns ()
#define function transferFrom(address,address,uint256) nonpayable returns ()
#define function safeTransferFrom(address,address,uint256) nonpayable returns ()
#define function safeTransferFrom(address,address,uint256,bytes) nonpayable returns ()
​
#define function approve(address,uint256) nonpayable returns ()
#define function setApprovalForAll(address,bool) nonpayable returns ()
​
#define function getApproved(uint256) view returns (address)
#define function isApprovedForAll(address,address) view returns (bool)
#define function ownerOf(uint256) view returns (address)
#define function balanceOf(address) view returns (uint256)
#define function supportsInterface(bytes4) view returns (bool)
​
// Events
#define event Transfer(address,address,uint256)
#define event Approval(address,address,uint256)
#define event ApprovalForAll(address,address,bool)
​
/* Constants */
#define constant HORSE_HAPPY_IF_FED_WITHIN_CONST = 0x0000000000000000000000000000000000000000000000000000000000015180 // 1 days
​
/* Storage Slots */
#define constant OWNER_LOCATION = FREE_STORAGE_POINTER()
#define constant HORSE_FED_TIMESTAMP_LOCATION = FREE_STORAGE_POINTER()
#define constant BALANCE_LOCATION = FREE_STORAGE_POINTER()
#define constant SINGLE_APPROVAL_LOCATION = FREE_STORAGE_POINTER()
​
// "NON_PAYABLE" Revert Message String
#define constant NON_PAYABLE_ERROR = 0xb4e4f4e5f50415941424c45000000000000000000000000000000000000000000
#define constant NON_PAYABLE_LENGTH = 0x0b
​
// Immutables offsets
#define constant NAME_OFFSET =          0x0000000000000000000000000000000000000000000000000000000000000080
#define constant NAME_LENGTH_OFFSET =   0x00000000000000000000000000000000000000000000000000000000000000a0
#define constant SYMBOL_OFFSET =        0x0000000000000000000000000000000000000000000000000000000000000020
#define constant SYMBOL_LENGTH_OFFSET = 0x0000000000000000000000000000000000000000000000000000000000000040
​
/* HorseStore Methods */
​
#define macro HORSE_HAPPY_IF_FED_WITHIN() = takes (0) returns (0) {
    [HORSE_HAPPY_IF_FED_WITHIN_CONST] // [HORSE_HAPPY_IF_FED_WITHIN]
    0x00 mstore
    0x20 0x00 return
}
​
#define macro GET_HORSE_FED_TIMESTAMP() = takes (0) returns (0) {
    0x04 calldataload              // [horseId]
    [HORSE_FED_TIMESTAMP_LOCATION] // [HORSE_FED_TIMESTAMP_LOCATION, horseId]
    LOAD_ELEMENT_FROM_KEYS(0x00)   // [horseFedTimestamp] // This runs an sload too
​
    0x00 mstore                    // [] Store value in memory.
    0x20 0x00 return               // Returns what' sin memory
}
​
​
​
#define macro FEED_HORSE() = takes (0) returns (0) {
    timestamp                       // [timestamp]
    0x04 calldataload               // [horseId, timestamp]
    // We setup for the STORE_ELEMENT_FROM_KEYS macro with:
    // mapping Storage Slot (this is used to calc the value storage slot), key, newValue
    [HORSE_FED_TIMESTAMP_LOCATION]  // [HORSE_FED_TIMESTAMP_LOCATION, horseId, timestamp]
    STORE_ELEMENT_FROM_KEYS(0x00)   // []
    stop
}
​
#define macro IS_HAPPY_HORSE() = takes (0) returns (0) {
    0x04 calldataload                   // [horseId]
    [HORSE_FED_TIMESTAMP_LOCATION]      // [HORSE_FED_TIMESTAMP_LOCATION, horseId]
    LOAD_ELEMENT_FROM_KEYS(0x00)        // [horseFedTimestamp]
    timestamp                           // [timestamp, horseFedTimestamp]
    dup2 dup2                           // [timestamp, horseFedTimestamp, timestamp, horseFedTimestamp]
    sub                                 // [timestamp - horseFedTimestamp, timestamp, horseFedTimestamp]
    [HORSE_HAPPY_IF_FED_WITHIN_CONST]   // [HORSE_HAPPY_IF_FED_WITHIN, timestamp - horseFedTimestamp, timestamp, horseFedTimestamp]
    gt                                  // [HORSE_HAPPY_IF_FED_WITHIN > timestamp - horseFedTimestamp, timestamp, horseFedTimestamp]
    start_return_true jumpi             // [timestamp, horseFedTimestamp]
    eq                                  // [timestamp == horseFedTimestamp]
    start_return
    jump
​
    start_return_true:
    0x01
​
    start_return:
    // Store value in memory.
    0x00 mstore
​
    // Return value
    0x20 0x00 return
}
​
//////////////////////////////////////////////////////////////
//                            ERC721 FUNCTIONS
///////////////////////////////////////////////////////////////
​
/// @notice Constructor
#define macro ERC721_CONSTRUCTOR() = takes (0) returns (0) {
    // Constructor arguments:
    // ?, name_size, name, ?, symbol_size, symbol
​
    // This constructor will return the runtime bytecode with all the
    // constructor arguments concatenated at the end.
​
    // Copy the runtime bytecode with constructor argument concatenated.
    0xb                                     // [offset] - constructor code size
    dup1                                    // [offset, offset]
    codesize                                // [total_size, offset, offset]
    sub                                     // [runtime_size, offset]
    dup1                                    // [runtime_size, runtime_size, offset]
    swap2                                   // [offset, runtime_size, runtime_size]
    returndatasize                          // [return_offset, offset, runtime_size, runtime_size]
    codecopy                                // [runtime_size]
​
    // Return the runtime bytecode.
    returndatasize                          // [return_offset, runtime_size]
    return                                  // []
}
​
#define macro CONSTRUCTOR() = takes (0) returns (0) {
    ERC721_CONSTRUCTOR()
}
​
#define macro MAIN() = takes (0) returns (0) {
    // Identify which function is being called.
    0x00 calldataload 0xE0 shr
​
    dup1 __FUNC_SIG(feedHorse) eq feedHorse jumpi
    dup1 __FUNC_SIG(isHappyHorse) eq isHappyHorse jumpi
    dup1 __FUNC_SIG(horseIdToFedTimeStamp) eq horseIdToFedTimeStamp jumpi
    dup1 __FUNC_SIG(mintHorse) eq mintHorse jumpi
    dup1 __FUNC_SIG(HORSE_HAPPY_IF_FED_WITHIN) eq horseHappyIfFedWithin jumpi
​
    dup1 __FUNC_SIG(approve) eq approve jumpi
    dup1 __FUNC_SIG(setApprovalForAll) eq setApprovalForAll jumpi
    dup1 __FUNC_SIG(transferFrom) eq transferFrom jumpi
​
    dup1 __FUNC_SIG(name) eq name jumpi
    dup1 __FUNC_SIG(symbol) eq symbol jumpi
    dup1 __FUNC_SIG(tokenURI) eq tokenURI jumpi
    dup1 __FUNC_SIG(supportsInterface)eq supportsInterface jumpi
​
    dup1 __FUNC_SIG(getApproved) eq getApproved jumpi
    dup1 __FUNC_SIG(isApprovedForAll) eq isApprovedForAll jumpi
​
    dup1 __FUNC_SIG(balanceOf) eq balanceOf jumpi
    dup1 __FUNC_SIG(ownerOf)eq ownerOf jumpi
​
    dup1 __FUNC_SIG(safeTransferFrom) eq safeTransferFrom jumpi
    dup1 __FUNC_SIG("safeTransferFrom(address,address,uint256,bytes)") eq safeTransferFromData jumpi
​
    // Revert on failed dispatch
    0x00 dup1 revert
​
    feedHorse:
        FEED_HORSE()
    isHappyHorse:
        IS_HAPPY_HORSE()
    mintHorse:
        MINT_HORSE()
    horseIdToFedTimeStamp:
        GET_HORSE_FED_TIMESTAMP()
    horseHappyIfFedWithin:
        HORSE_HAPPY_IF_FED_WITHIN()
​
    approve:
        APPROVE()
    setApprovalForAll:
        SET_APPROVAL_FOR_ALL()
    transferFrom:
        TRANSFER_FROM()
    name:
        NAME()
    symbol:
        SYMBOL()
    tokenURI:
        TOKEN_URI()
    supportsInterface:
        SUPPORTS_INTERFACE()
    getApproved:
        GET_APPROVED()
    isApprovedForAll:
        IS_APPROVED_FOR_ALL()
    balanceOf:
        BALANCE_OF()
    ownerOf:
        OWNER_OF()
    safeTransferFrom:
        SAFE_TRANSFER_FROM()
    safeTransferFromData:
        SAFE_TRANSFER_FROM_WITH_DATA()
    stop
}
​
​
////////////////////////////////////////////////////
////////////////// ERC721 Methods //////////////////
////////////////////////////////////////////////////
​
​
/// >>>>>>>>>>>>>>>>>>>>>  VIEW FUNCTIONS  <<<<<<<<<<<<<<<<<<<<<< ///
​
/// @notice Name
/// @notice Returns the token name string
#define macro NAME() = takes (0) returns (0) {
    NON_PAYABLE()                               // []
    _GET_IMMUTABLE(NAME_OFFSET, 0x00)           // [name_value]
    _GET_IMMUTABLE(NAME_LENGTH_OFFSET, 0x00)    // [name_length, name_value]
    0x20 0x00 mstore                            // [name_length, name_value]
    0x20 mstore                                 // [name_value]
    0x40 mstore                                 // []
    0x60 0x00 return                            // []
}
​
/// @notice Symbol
/// @notice Returns the symbol of the token
#define macro SYMBOL() = takes (0) returns (0) {
    NON_PAYABLE()                               // []
    _GET_IMMUTABLE(SYMBOL_OFFSET, 0x00)         // [symbol_value]
    _GET_IMMUTABLE(SYMBOL_LENGTH_OFFSET, 0x00)  // [symbol_length, symbol_value]
    0x20 0x00 mstore                            // [symbol_length, symbol_value]
    0x20 mstore                                 // [symbol_value]
    0x40 mstore                                 // []
    0x60 0x00 return                            // []
}
​
/// @notice Balance Of
/// @notice Returns the balance of the given address
#define macro BALANCE_OF() = takes (0) returns (0) {
    NON_PAYABLE()                                       // []
    0x04 calldataload                                   // [account]
    // revert if account is zero address
    dup1 continue jumpi
    ZERO_ADDRESS(0x00)
    continue:
    [BALANCE_LOCATION] LOAD_ELEMENT_FROM_KEYS(0x00)     // [balance]
    0x00 mstore                                         // []
    0x20 0x00 return                                    // []
}
​
/// @notice Owner Of
/// @notice Returns the owner of the given token id
#define macro OWNER_OF() = takes (0) returns (0) {
    0x04 calldataload                               // [tokenId]
    [OWNER_LOCATION] LOAD_ELEMENT_FROM_KEYS(0x00)   // [owner]
    // revert if owner is zero address/not minted
    dup1 continue jumpi
    NOT_MINTED(0x00)
    continue:
    0x00 mstore                                     // []
    0x20 0x00 return                                // []
}
​
/// @notice Is Approved For All
/// @notice Returns whether the given operator is approved for all tokens of the given owner
#define macro IS_APPROVED_FOR_ALL() = takes (0) returns (0) {
    0x24 calldataload               // [to]
    0x04 calldataload               // [from, to]
    LOAD_ELEMENT_FROM_KEYS(0x00)    // [value]
    0x00 mstore                     // []
    0x20 0x00 return                // []
}
​
/// @notice Get Approved
/// @notice Returns the approved address for the given token id
#define macro GET_APPROVED() = takes (0) returns (0) {
    0x04 calldataload               // [tokenId]
    [SINGLE_APPROVAL_LOCATION]      // [approval_slot, tokenId]
    LOAD_ELEMENT_FROM_KEYS(0x00)    // [spender]
    0x00 mstore                     // []
    0x20 0x00 return                // []
}
​
/// @notice Token URI
#define macro TOKEN_URI() = takes (0) returns (0) {
    0x20 0x00 mstore
    0x00 0x20 mstore
    0x40 0x00 return
}
​
/// @notice Checks if the given interface is supported
#define macro SUPPORTS_INTERFACE() = takes (0) returns (0) {
    // grab interfaceId
    0x04 calldataload       // [interfaceId]
    0xe0 shr                // [right_aligned_interfaceId]
​
    // Check if erc165 interfaceId
    dup1                    // [interfaceId, interfaceId]
    0x01ffc9a7 eq           // [is_erc165, interfaceId]
    is_interface jumpi
​
    // Check if erc721 interfaceId
    dup1                    // [interfaceId, interfaceId]
    0x80ac58cd eq           // [is_erc721, interfaceId]
    is_interface jumpi
​
    // Check if erc721Metadata interfaceId
    0x5b5e139f eq           // [is_erc721Metadata]
    is_interface jumpi
​
    // Return false (0x00)
    0x00 mstore             // []
    0x20 0x00 return        // []
​
    // Return true (0x01)
    is_interface:
        pop                 // []
        0x01 0x00 mstore    // []
        0x20 0x00 return    // []
}
​
/// >>>>>>>>>>>>>>>>>>>>>  INTERNAL FUNCTIONS  <<<<<<<<<<<<<<<<<<<<<< ///
​
/// @notice Mint
/// @notice Mints a new token
/// @dev The Mint function is payable
#define macro _MINT() = takes (2) returns (0) {
    // Input stack:                                 // [to, tokenId]
    // Output stack:                                // []
​
    // Check that the recipient is valid
    dup1 iszero invalid_recipient jumpi             // [to, tokenId]
​
    // Create the minting params
    0x00 dup3                                       // [tokenId, from (0x00), to, tokenId]
​
    // Check token ownership
    [OWNER_LOCATION] LOAD_ELEMENT_FROM_KEYS(0x00)   // [owner, from (0x00), to, tokenId]
    unauthorized jumpi
​
    // Give tokens to the recipient.
    TRANSFER_GIVE_TO()                              // [from (0x00), to, tokenId]
​
    // Emit the transfer event.
    __EVENT_HASH(Transfer)                          // [sig, from (0x00), to, tokenId]
    0x00 0x00 log4                                  // []
​
    // Continue Executing
    cont jump
​
    invalid_recipient:
        INVALID_RECIPIENT(0x00)
​
    unauthorized:
        ALREADY_MINTED(0x00)
​
    cont:
}
​
/// @notice Burn
/// @notice Burns the token with the given id
#define macro _BURN() = takes (1) returns (0) {
    // Input stack:                                 // [tokenId]
    NON_PAYABLE()                                   // [tokenId]
​
    dup1                                            // [tokenId, tokenId]
    [OWNER_LOCATION] LOAD_ELEMENT_FROM_KEYS(0x00)   // [owner, tokenId]
​
    // Check that the recipient is valid
    dup1 iszero                                     // [owner == 0, owner, tokenId]
    not_minted jumpi                                // [owner, tokenId]
​
    // Create the burning params
    0x00 swap1                                      // [owner, to (0x00), tokenId]
​
    // Reduce the balance of owner by 1
    0x01 dup2                                       // [owner, 1, owner, to, tokenId]
    [BALANCE_LOCATION] LOAD_ELEMENT_FROM_KEYS(0x00) // [balance, 1, owner, to, tokenId]
    sub dup2                                        // [owner, balance-1, owner, to, tokenId]
    [BALANCE_LOCATION]
    STORE_ELEMENT_FROM_KEYS(0x00)                   // [owner, to, tokenId]
​
    // Set the owner of the token to 0x00
    0x00 dup4 [OWNER_LOCATION]                      // [slot, owner, 0x00, owner, to, tokenId]
    STORE_ELEMENT_FROM_KEYS(0x00)                   // [owner, to, tokenId]
​
    // Set the approval of the token to 0x00 for the owner
    0x00 dup4 [SINGLE_APPROVAL_LOCATION]            // [slot, owner, 0x00, owner, to, tokenId]
    STORE_ELEMENT_FROM_KEYS(0x00)                   // [owner, to, tokenId]
​
    // Emit the transfer event.
    __EVENT_HASH(Transfer)                          // [sig, owner, to (0x00), tokenId]
    0x00 0x00                                       // [0, 0, sig, owner, to (0x00), tokenId]
    log4                                            // []
​
    // Continue Executing
    cont jump
​
    not_minted:
        NOT_MINTED(0x00)
​
    cont:
}
​
/// @notice Retrives an "immutable" from the runtime bytecode.
#define macro _GET_IMMUTABLE(offset_end, free_memory) = takes (0) returns (1) {
    0x20                        // [size]
    <offset_end> codesize sub   // [offset_code, size]
    <free_memory>               // [offset_memory, offset_code, size]
    codecopy                    // []
    <free_memory> mload         // [value]
}
​
/// >>>>>>>>>>>>>>>>>>>>>  EXTERNAL FUNCTIONS  <<<<<<<<<<<<<<<<<<<<<< ///
​
/// @notice Approve
/// @notice Approves a spender for a specific token
#define macro APPROVE() = takes (0) returns (0) {
    // Load the token owner
    0x24 calldataload dup1          // [tokenId, tokenId]
    [OWNER_LOCATION]
    LOAD_ELEMENT_FROM_KEYS(0x00)    // [owner, tokenId]
    dup1 caller eq                  // [is_sender_owner, owner, tokenId]
​
    // Check if approved for all
    caller dup3                     // [owner, msg.sender, is_sender_owner, owner, tokenId]
    LOAD_ELEMENT_FROM_KEYS(0x00)    // [is_approved_for_all, is_sender_owner, owner, tokenId]]
    or cont jumpi                   // [owner, tokenId]
        not_authorized jump
    cont:
​
    // Store approval
    0x04 calldataload dup1 dup4     // [tokenId, spender, spender, owner, tokenId]
    [SINGLE_APPROVAL_LOCATION]
    STORE_ELEMENT_FROM_KEYS(0x00)   // [spender, owner, tokenId]
    swap1                           // [owner, spender, tokenId]
​
    // Emit the approval event
    __EVENT_HASH(Approval)                          // [sig, owner, spender, tokenId]
    0x00 0x00 log4                                  // []
​
    stop
​
    not_authorized:
        UNAUTHORIZED(0x00)
}
​
/// @notice Set Approval For All
/// @notice Sets an operator as approved for all tokens of the caller
#define macro SET_APPROVAL_FOR_ALL() = takes (0) returns (0) {
    // Store the operator as approved for all
    0x24 calldataload                               // [approved]
    0x04 calldataload                               // [operator, approved]
    caller                                          // [msg.sender, operator, approved]
    STORE_ELEMENT_FROM_KEYS(0x00)                   // []
​
    // Emit the ApprovalForAll event
    0x24 calldataload                               // [approved]
    0x04 calldataload                               // [operator, approved]
    caller                                          // [msg.sender, operator, approved]
    __EVENT_HASH(ApprovalForAll)                    // [sig, owner, operator]
    0x00 0x00                                       // [0, 32, sig, owner, operator]
    log4                                            // []
​
    // Stop execution
    stop
}
​
/// @notice Transfer From
/// @notice Transfers a token from one address to another
#define macro TRANSFER_FROM() = takes (0) returns (0) {
    // Setup the stack for the transfer function.
    0x44 calldataload       // [tokenId]
    0x24 calldataload       // [to, tokenId]
    0x04 calldataload       // [from, to, tokenId]
​
    // Accounting Logic
    TRANSFER_TAKE_FROM()    // [from, to, tokenId]
    TRANSFER_GIVE_TO()      // [from, to, tokenId]
​
    // Emit the transfer event
    __EVENT_HASH(Transfer)  // [sig,from, to, tokenId]
    0x20 0x00 log4          // []
​
    // Stop execution
    stop
}
​
/// @notice Safe Transfer From
#define macro SAFE_TRANSFER_FROM() = takes (0) returns (0) {
    // Setup the stack for the transfer function.
    0x44 calldataload       // [tokenId]
    0x24 calldataload       // [to, tokenId]
    0x04 calldataload       // [from, to, tokenId]
​
    TRANSFER_TAKE_FROM()    // [from, to, tokenId]
    TRANSFER_GIVE_TO()      // [from, to, tokenId]
​
    // Emit the transfer event
    __EVENT_HASH(Transfer)  // [sig, from, to, tokenId]
    0x00 0x00 log4          // []
​
    // Make sure we can transfer to the recipient
    0x24 calldataload       // [to]
    dup1 extcodesize        // [to.code.length, to]
    iszero safe jumpi       // [to]
​
    // onERC721Received Selector
    0x150b7a02 dup1         // [onERC721Received, onERC721Received, to]
    0xE0 shl                // [onERC721Received_shifted, onERC721Received, to]
​
    // Store the left-shifted selector for call
    0x20 mstore             // [onERC721Received, to]
​
    // Store the msg.sender as the first arg
    caller 0x24 mstore      // [onERC721Received, to]
​
    // Store from as the second arg
    0x04 calldataload       // [from, onERC721Received, to]
    0x44 mstore             // [onERC721Received, to]
​
    // Id is the third arg
    0x44 calldataload       // [tokenId, onERC721Received, to]
    0x64 mstore             // [onERC721Received, to]
​
    // Blank bytes array as 4th arg (no data)
    0x80 0x84 mstore
    0x00 0xA4 mstore
​
    // Call address(to).onERC721Received(msg.sender, from, tokenId, "")
    0x20                    // [retSize, onERC721Received, to]
    0x00                    // [retOffset, retSize, onERC721Received, to]
    0xA4                    // [argSize, retOffset, retSize, onERC721Received, to]
    dup3                    // [argOffset, argSize, retOffset, retSize, onERC721Received, to]
    dup3                    // [value, argOffset, argSize, retOffset, retSize, onERC721Received, to]
    dup7                    // [to, value, argOffset, argSize, retOffset, retSize, onERC721Received, to]
    gas                     // [gas, to, value, argOffset, argSize, retOffset, retSize, onERC721Received, to]
    call                    // [success, onERC721Received, to]
​
    // Revert if call isn't successful
    cont jumpi              // [onERC721Received, to]
    0x00 dup1 revert
    cont:
​
    // Compare the return data to the onERC721Received selector
    0x00 mload 0xE0 shr     // [response, onERC721Received, to]
    eq safe jumpi           // [to]
​
    // Revert if the return data is not accepted
    UNSAFE_RECIPIENT(0x00)
​
    // Stop execution if safe
    safe:
    stop
}
​
#define macro SAFE_TRANSFER_FROM_WITH_DATA() = takes (0) returns (0) {
    // Setup the stack for the transfer function.
    0x44 calldataload       // [tokenId]
    0x24 calldataload       // [to, tokenId]
    0x04 calldataload       // [from, to, tokenId]
​
    TRANSFER_TAKE_FROM()    // [from, to, tokenId]
    TRANSFER_GIVE_TO()      // [from, to, tokenId]
​
    // Emit the transfer event.
    __EVENT_HASH(Transfer)  // [sig, from, to, tokenId]
    0x00 0x00 log4          // []
​
    // Make sure we can transfer to the recipient
    0x24 calldataload       // [to]
    dup1 extcodesize        // [to.code.length, to]
    iszero safe jumpi       // [to]
​
    // onERC721Received Selector
    0x150b7a02 dup1         // [onERC721Received, onERC721Received, to]
    0xE0 shl                // [onERC721Received_shifted, onERC721Received, to]
​
    // Store the left-shifted selector for call
    0x20 mstore             // [onERC721Received, to]
​
    // Store the msg.sender as the first arg
    caller 0x24 mstore      // [onERC721Received, to]
​
    // Store from as the second arg
    0x04 calldataload       // [from, onERC721Received, to]
    0x44 mstore             // [onERC721Received, to]
​
    // Id is the third arg
    0x44 calldataload       // [tokenId, onERC721Received, to]
    0x64 mstore             // [onERC721Received, to]
​
    0x84 calldataload       // [len(data), onERC721Received, to]
    0x05 shl                // [len(data) * 0x20, onERC721Received, to]
    0x40 add                // [len(data) * 0x20 + 0x40, onERC721Received, to]
    dup1                    // [len(data) * 0x20 + 0x40, len(data) * 0x20 + 0x40, onERC721received, to]
    0x64                    // [0x64, len(data) * 0x20 + 0x40, len(data) * 0x20 + 0x40, onERC721received, to]
    0x84                    // [0x20, 0x64, len(data) * 0x20 + 0x40, len(data) * 0x20 + 0x40, onERC721received, to]
    calldatacopy            // [len(bytes), onERC721received, to]
​
    // Call address(to).onERC721Received(msg.sender, from, tokenId, bytes)
    0x20                    // [retSize, len(bytes), onERC721Received, to]
    0x00                    // [retOffset, retSize, len(bytes), onERC721Received, to]
    swap1 swap2             // [len(bytes), retOffset, retSize, onERC721Received, to]
    0x64 add                // [argSize, retOffset, retSize, onERC721Received, to]
    dup3                    // [argOffset, argSize, retOffset, retSize, len(bytes), onERC721Received, to]
    dup3                    // [value, argOffset, argSize, retOffset, retSize, len(bytes), onERC721Received, to]
    dup7                    // [to, value, argOffset, argSize, retOffset, retSize, len(bytes), onERC721Received, to]
    gas                     // [gas, to, value, argOffset, argSize, retOffset, retSize, len(bytes), onERC721Received, to]
    call                    // [success, len(bytes), onERC721Received, to]
​
    // Revert if call isn't successful
    cont jumpi              // [len(bytes), onERC721Received, to]
    0x00 dup1 revert
    cont:
​
    // Compare the return data to the onERC721Received selector
    0x00 mload 0xE0 shr     // [response, onERC721Received, to]
    eq safe jumpi           // [to]
​
    // Revert if the return data is not accepted
    UNSAFE_RECIPIENT(0x00)
​
    // Stop execution if safe
    safe:
    stop
}
​
/// >>>>>>>>>>>>>>>>>>>>>  INTERNAL HELPERS  <<<<<<<<<<<<<<<<<<<<<< ///
​
/// @notice Internal Macro to update Transfer from accounting
#define macro TRANSFER_TAKE_FROM() = takes (3) returns (3) {
    // Input stack: [from, to, tokenId]
​
    // If from !== ownerOf[tokenId] revert with "WRONG_FROM"
    dup1 dup4                                       // [tokenId, from, from, to, tokenId]
    [OWNER_LOCATION] LOAD_ELEMENT_FROM_KEYS(0x00)   // [owner, from, from, to, tokenId]
    eq cont jumpi                                   // [from, to, tokenId]
    WRONG_FROM(0x00)
    cont:
​
    // If to === address(0) revert with "INVALID_RECIPIENT"
    dup2 continue jumpi                             // [from, to, tokenId]
    INVALID_RECIPIENT(0x00)
    continue:
​
    // Check if msg.sender == from
    dup1 caller eq                                  // [msg.sender == from, from, to, tokenId]
    is_authorized jumpi                             // [from, to, tokenId]
​
    // Check if approved for all
    caller dup2                                     // [from, msg.sender, from, to, tokenId]
    LOAD_ELEMENT_FROM_KEYS(0x00)                    // [is_approved_for_all, from, to, tokenId]
    is_authorized jumpi                             // [from, to, tokenId]
​
    // Check if approved for tokenId
    dup3                                            // [tokenId, from, to, tokenId]
    [SINGLE_APPROVAL_LOCATION]                      // [SINGLE_APPROVAL_LOCATION, tokenId, from, to, tokenId]
    LOAD_ELEMENT_FROM_KEYS(0x00)                    // [address_approved_for_tokenId, from, to, tokenId]
    caller eq is_authorized jumpi                   // [from, to, tokenId]
​
    // If msg.sender != from && !isApprovedForAll[from][msg.sender] && msg.sender != getApproved[id],
    UNAUTHORIZED(0x00)
​
    is_authorized:
​
    // Update balance of from
    0x01 dup2                                       // [from, 1, from, to, tokenId]
    [BALANCE_LOCATION] LOAD_ELEMENT_FROM_KEYS(0x00) // [balance, 1, from, to, tokenId]
    sub dup2                                        // [from, balance-1, from, to, tokenId]
    [BALANCE_LOCATION]
    STORE_ELEMENT_FROM_KEYS(0x00)                   // [from, to, tokenId]
}
​
/// @notice Internal Macro to update Transfer to accounting
#define macro TRANSFER_GIVE_TO() = takes (3) returns (3) {
    // retrieve balance
    // input stack:                 // [from, to, tokenId]
    dup2                            // [to, from, to, tokenId]
	[BALANCE_LOCATION]              // [balance_slot, to, from, to, tokenId]
    LOAD_ELEMENT_FROM_KEYS(0x00)    // [balance, from, to, tokenId]
    0x01 add                        // [balance+1, from, to, tokenId]
​
    // update balance
	dup3                            // [to, balance+1, from, to, tokenId]
    [BALANCE_LOCATION]              // [balance_slot, to, balance+1, from, to, tokenId]
    STORE_ELEMENT_FROM_KEYS(0x00)   // [from, to, tokenId]
​
    // update ownerOf
    dup2 dup4                       // [tokenId, to, from, to, tokenId]
    [OWNER_LOCATION]                // [owner_slot, tokenId, to, from, to, tokenId]
    STORE_ELEMENT_FROM_KEYS(0x00)   // [from, to, tokenId]
​
    // update approval
    0x00 dup4                       // [tokenId, address(0), from, to, tokenId]
    [SINGLE_APPROVAL_LOCATION]      // [approval_slot, tokenId, address(0), from, to, tokenId]
    STORE_ELEMENT_FROM_KEYS(0x00)   // [from, to, tokenId]
}
​
/// @notice Reverts if the call has a non-zero value
/// @notice Reverts with message "NON_PAYABLE"
#define macro NON_PAYABLE() = takes (0) returns (0) {
    [NON_PAYABLE_ERROR]      // ["NON_PAYABLE"]
    [NON_PAYABLE_LENGTH]     // [11 (length), "NON_PAYABLE"]
    callvalue iszero         // [msg.value == 0, 11 (length), "NON_PAYABLE"]
    REQUIRE()                // []
}
```
</details>

Don't worry looking the implementation got long a sudden, it is just that instead of importing the `ERC721` implementation of `Huffmate` we copied it in `HorseStore.huff`

Now that we've inherited this functionality, we're still going to have to define `TOTAL_SUPPLY` constant and the getter macro for it:

```js
#define constant TOTAL_SUPPLY = FREE_STORAGE_POINTER()
​
#define macro GET_TOTAL_SUPPLY() = takes (0) returns (0) {
    [TOTAL_SUPPLY]    // [TOTAL_SUPPLY]
    sload             // [totalSupply]
    0x00 mstore
    0x20 0x00 return
}
```

Now, `MINT_HORSE()`  

```js
#define macro MINT_HORSE() = takes(0) returns(0) {
    [TOTAL_SUPPLY]           // [TOTAL_SUPPLY]
    sload                    // [totalSupply]
    dup1                     // [totalSupply, totalSupply]
}
```
Next `msg.sender`, as that's to whom the token is being minted. Fortunately we've an opcode specifically to reference the `CALLER`.

![a-quick-function-then-huffmate1](images/a-quick-function-then-huffmate1.png)

This opcode will add the 20 byte address of the callers account to the top of stack!

Now we have `msg.sender` and the current `totalSupply`, we can use one of the macros we inherited from Huffmate's ERC721 implementation: `MINT()`.

Also we simply need to increment `totalSupply` value by 1, we do this by pushing `0x01` and executing the `add` operation. Finally this new incremented value is stored in memory at the location of `TOTAL_SUPPLY`.

```js
#define macro MINT_HORSE() = takes(0) returns(0) {
    [TOTAL_SUPPLY]       // [TOTAL_SUPPLY]
    sload                // [totalSupply]
    dup1                 // [totalSupply, totalSupply]
    caller               // [msg.sender, totalSupply, totalSupply]
    MINT()               // [totalSupply]
    0x01                 // [0x01, totalSupply]
    add                  // [totalSupply + 1]
    [TOTAL_SUPPLY]       // [TOTAL_SUPPLY, totalSupply + 1]
    sstore               // []
    stop
}
```
#### Last: The Constructor

Part of what we inherited for ERC721 functionality includes an ERC721 constructor. This is not in detail, feel free to check it out if you're interested, but the use of this constructor means 2 things here:  

First - We need to deploy contract a very specific way. If you look at `HorseStoreV2HuffTest.t.sol`, Huff Deployer is set up with args, which means deployment must pass the necessary parameters of `NFT_NAME` and `NFT_SYMBOL` for constructor.

```solidity
function setUp() public override {
    horseStore = HorseStore(HuffDeployer.config().with_args(bytes.concat(abi.encode(NFT_NAME), abi.encode(NFT_SYMBOL)))).deploy(horseStoreLocation)
}
```

Second - This Huff constructor is super simple and really just looks like this:

```js
define macro CONSTRUCTOR() = takes(0) returns(0) {
    ERC721_CONSTRUCTOR()
}
```

#### ERC721 and totalSupply Dispatcher/Interface

Adding:

```js
// interface
#define function totalSupply() view returns (uint256)
​
// function dispatcher
​
dup1 __FUNC_SIG(totalSupply) eq totalSupply jumpi
​
totalSupply:
    GET_TOTAL_SUPPLY()
```

Okay! the things are done, You can now run `huffc ./src/horseStoreV2/HorseStore.huff` and `forge test` to assure thing are compiling as expected!


### Huff, Yul, and Solidity Gas Comparisons
Assuming all tests are passing, one of the coolest things this set up allows us to do is directly compare the gas costs of each of tests using the command

```bash
forge snapshot
```

This is going to run all of tests, but keep a record of gas costs in a local file named `.gas-snapshot`.

[huff-yul-and-solidity-gas-comparison1](images/huff-yul-and-solidity-gas-comparison1.png)


This output file lets us compare the gas costs of each test performed for each of implementations. We can see things like:

```bash
- HorseStoreHuff:testReadValue() (gas: 7419)
- HorseStoreSolc:testReadValue() (gas: 7525)
```

Huff is more gas efficient than Solidity!

```bash
- HorseStoreHuff:testWriteValue(uint256) (runs:256, u: 27008, ~: 28097)
- HorseStoreSolc:testWriteValue(uint256) (runs:256, u: 27251, ~: 28340)
```

Huff wins again! Let's look at one comparison from HorseStoreV2:

```bash
- HorseStoreHuffV2:testFeedingHorseUpdatesTimestamps() (gas: 106119)
- HorseStoreSolcV2:testFeedingHorseUpdatesTimestamps() (gas: 115149)
```
Wow! It's nearly 10,000 more gas in raw Solidity than it is in raw Huff. When looking at comparisons like this, it's easy to begin to see the advantages of coding in low level languages like Huff and Yul.

Always remember the trade-offs that are made to save this gas however. This saved gas we see is a product of all the checks skipped the implementation of in Huff, checks meant to keep people safe. We skipped checking for msg.value and calldata length for example. These checks exist for a reason and we should be confident and conscientious when we choose to omit them.

# Recap

frankly it's not easy stuff.
Coded HorseStoreV1 and and HorseStoreV2 contracts in Solidity, Huff, Yul - essentially bytecode level stuff

### The Stack, Memory and Storage
How the stack, memory and storage work and how they interact with each other.

* Memory is temporary, this is the space in which we interact with data, this is cleared after execution

* Storage is permanent and data here will persist after execution.
It was also covered that Solidity has something called a `free memory pointer` at `0x40`, the data at this location always points to the next free location in memory and must be updated any time memory is written to.

```js
PUSH1 0x80  // [0x80]
PUSH1 0x40  // [0x40, 0x80]
MSTORE      // []  // Memory: 0x40:0x80
```

#### Breaking Down Solidity

A walkthrough the process of breaking down a Solidity smart contract into it's opcodes and exactly how one of these contracts functions, code by code and learnt what every single opcode it contained does. [evm.codes](https://www.evm.codes/) as a reference point for opcodes is an invaluable resource, use it well.

Introduced Huff as a low level programming language that allows developers the potential save a great deal of gas by optimizing the opcodes a smart contract uses.
In addition to Huff a brief on Yul and one can leverage Yul for inline assembly to allow granular control over smart contract functionality and gas costs directly in Solidity smart contracts. While investigating Yul, wrote an entire smart contract in Yul! This isn't normal, but it sure was fun.

#### Testing

Also how one can setup a workspace for Differential Tests which allows to perform the same tests across different code bases! It gives the ability to perform the same tests on Huff, Solidity and Yul contracts with very minimal changes to tests.
This also allowed direct comparison on gas costs of each of these implementations!


#### Foundry Debugger
Briefly experimented with Foundry's Debugger which is accessed with
`forge --debug <testName>`
This will allow to step through test's execution, opcode by opcode, much like the [evm.codes playground](https://www.evm.codes/playground).

#### Complex, Low Level Contracts

One of the biggest things was write a complex contract all in Huff which included things like:

* imports

* ERC721s

* Mappings

These are not simple concepts when working directly with opcodes and having mastered them here you'll be well prepared.
Also the libraries like `Huffmate` are valuable to do the heavy lifting when programming in low level code.

### Bytecode
The smart contracts when compiled can be broken into 3 distinct sections in their bytecode:

* Contract Creation Code

* Runtime Code

* Metadata
* 
Now you got the ability to translate these sections of bytecode into opcodes and derive what a smart contract is doing - whether or not it's been verified! This is an incredibly powerful skill in security research.

