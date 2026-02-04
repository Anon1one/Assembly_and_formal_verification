# Deconstructing a Solidity Smart Contract

Here, we're going to crack open our solidity contract and walk through it opcode by opcode to understand what it does and why's it does it.

Reminder, this is how contract looks like:  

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
It's going to be heavy, but it's also going to be a lot of fun.

![this_gonna_be_fun](images/this_gonna_be_fun.webp)

When you're ripping apart the binary of a contract you should always be asking yourself What is this doing? and Why is this here? By the end of this you'll be a gas optimizing monster and you'll be able to critique compilers (though gas optimizoors dunking on compilers is a bit of a Twitter meme - don't go too hard haha).

## Breaking Down Solidity
Working file `breakdowns/`

Navigate to `out/horseStoreV1/HorseStore.sol/HorseStore.json`. This is the ABI of our deployed HorseStore contract. Within this file you'll find a bytecode object with an object property. This represents our opcodes for the contract in bytecode!

![solidity-opcodes-from-bytecode1](images/solidity-opcodes-from-bytecode1.png)

Create a new file named `solc-breakdowns.c++`. This won't actually be a C++ file, but some of the syntax highlighting for C++ will make things easier on us. You may paste your bytecode to the top of this file as a comment for reference.

As we know, every 2 digits in this bytecode represents an opcode. For example, the very first pair `60` is `PUSH1`. We could absolutely go through the bytecode, pair by pair and break things down that way.

But that's a lot of work.

Take the bytecode and paste it into the [evm.codes playground](https://www.evm.codes/playground). By switching the left panel to `mneumonic` via the drop down we'll be given a list of the opcodes for this contract!  

Paste this `mneumonic` in the `solc-breakdowns.c++`

### Starting the Op Code Breakdown

Recall, the 3 sections found in a smart contract's bytecode and start from the top!

<details>
<summary> bytecode </summary>
0x6080604052348015600e575f80fd5b5060a58061001b5f395ff3fe6080604052348015600e575f80fd5b50600436106030575f3560e01c8063cdfead2e146034578063e026c017146045575b5f80fd5b6043603f3660046059565b5f55565b005b5f5460405190815260200160405180910390f35b5f602082840312156068575f80fd5b503591905056fea2646970667358fe1220fe01fe6c40d0ed98f16c7769ffde7109d5fe9f9dfefe31769a77032ceb92497a64736f6c63430008140033

</details>

>**_NOTE_** The bytecode in this repo's `solc-breakdowns.c++`, is different that what is explained here, this may be due to solc versions, the important things is to understand the process and mechanism
   
1. Contract Creation

2. Runtime

3. Metadata

## Contract Creation Code

```js
0x6080604052
​
Op Codes:
PUSH1 0x80
PUSH1 0x40
MSTORE
```
This section of bytecode is going to be seen in almost every contract you work with and represents the first part of the `Contract Creation Code`. Any time we send a transaction on chain, the entry point of our transaction will be the first couple opcodes.
```js
PUSH1 0x80
PUSH1 0x40
MSTORE
```
These opcodes represent Solidity's `Free Memory Pointer`. Their execution, in order will:

1. Push 0x80 to the stack

2. Push 0x40 to the stack

3. Stores the value of 0x80, offset by 0x40 into memory

We said memory as an array with slots demarked with indexes. This isn't entirely accurate. Memory is more accurately a string of bytes with sections denoted by 32 byte offsets which represent areas in which we would store 32 byte sized pieces of data.  

A part of memory management is keeping track of where in this memory "array" we have free memory available (to avoid overwriting previously stored data!). This is where the `free memory pointer` comes in.

What these opcodes are doing, is making a note of where our free memory is located, at 0x40. The idea being that every time we want to write to memory, we'll do 3 things:

1. Check the value stored at 0x40 to determine where free memory is available

2. write our data to the free memory location

3. update the `free memory pointer` (0x40) with the new location of free memory

In Solidity `0x40` is special and exists as this `free memory pointer`. Not all languages share this feature however, Vyper and Huff being notable examples of not having a `free memory pointer`
<details>
<summary> Opcodes </summary>

```js
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE     //<---- We are here!
    DUP1
    ISZERO
    PUSH1 0x0e
    JUMPI
    PUSH0
    DUP1
    REVERT
    JUMPDEST
    POP
    PUSH1 0xa5
    DUP1
    PUSH2 0x001b
    PUSH0
    CODECOPY
    PUSH0
    RETURN
    INVALID
    PUSH1 0x80
    PUSH1 0x40
    MSTORE
    CALLVALUE
    DUP1
    ISZERO
    PUSH1 0x0e
    JUMPI
    PUSH0
    DUP1
    REVERT
    JUMPDEST
    POP
    PUSH1 0x04
    CALLDATASIZE
    LT
    PUSH1 0x30
    JUMPI
    PUSH0
    CALLDATALOAD
    PUSH1 0xe0
    SHR
    DUP1
    PUSH4 0xcdfead2e
    EQ
    PUSH1 0x34
    JUMPI
    DUP1
    PUSH4 0xe026c017
    EQ
    PUSH1 0x45
    JUMPI
    JUMPDEST
    PUSH0
    DUP1
    REVERT
    JUMPDEST
    PUSH1 0x43
    PUSH1 0x3f
    CALLDATASIZE
    PUSH1 0x04
    PUSH1 0x59
    JUMP
    JUMPDEST
    PUSH0
    SSTORE
    JUMP
    JUMPDEST
    STOP
    JUMPDEST
    PUSH0
    SLOAD
    PUSH1 0x40
    MLOAD
    SWAP1
    DUP2
    MSTORE
    PUSH1 0x20
    ADD
    PUSH1 0x40
    MLOAD
    DUP1
    SWAP2
    SUB
    SWAP1
    RETURN
    JUMPDEST
    PUSH0
    PUSH1 0x20
    DUP3
    DUP5
    SUB
    SLT
    ISZERO
    PUSH1 0x68
    JUMPI
    PUSH0
    DUP1
    REVERT
    JUMPDEST
    POP
    CALLDATALOAD
    SWAP2
    SWAP1
    POP
    JUMP
    INVALID
    LOG2
    PUSH5 0x6970667358
    INVALID
    SLT
    KECCAK256
    INVALID
    ADD
    INVALID
    PUSH13 0x40d0ed98f16c7769ffde7109d5
    INVALID
    SWAP16
    SWAP14
    INVALID
    INVALID
    BALANCE
    PUSH23 0x9a77032ceb92497a64736f6c63430008140033
```
</details>

#### Non-Payable Constructor Check
When going through opcodes, you should repeadtedly ask yourself *What does this chunk do?*.

Typically you can look out for 'break points', things like `Revert` and `Return` to determine where a "chunk" starts and stops.

```js
CALLVALUE    // [msg.value]
DUP1         // [msg.value, msg.value]
ISZERO       // [msg.value == 0, msg.value]
PUSH1 0x0e   // [0x0e, msg.value == 0, msg.value]
JUMPI        // [msg.value]
PUSH0        // [0, msg.value]
DUP1         // [0, 0, msg.value]
REVERT       // [msg.value]
```

As the new opcode pops up, you know where to go [evm.codes](https://www.evm.codes/#34?fork=cancun)


`CALLVALUE` adds to the stack, the value included with the current call.

![msg_value-check1](images/msg_value-check1.png)

We then duplicate this value with `DUP1` and check if it's equal to zero with the conditional `ISZERO`.

![msg_value-check2](images/msg_value-check2.png)

Next it looks like we're setting up the executions response to this `ISZERO` conditional. We push a program counter/jump destination to the stack with `PUSH1` `0x0e` then execute `JUMPI`.

If the result of `ISZERO` is true (the msg.value is zero), the execution will jump to 0x0e to continue.

If the result of ISZERO is false (the msg.value is greater than zero), the execution won't jump. We see the next operations queues if we don't jump:

```js
PUSH0
PUSH0
REVERT
```
It's going to revert! You can even see this in our foundry script if you try to pass a value to our contract creation, in our test. It won't even let us compile!

![msg_value-check3](images/msg_value-check3.png)

<details>
<summary>Opcodes</summary>

```js
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE ✅
    DUP1 ✅
    ISZERO ✅
    PUSH1 0x0e ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST       //<---- We are here!
    POP
    PUSH1 0xa5
    DUP1
    PUSH2 0x001b
    PUSH0
    CODECOPY
    PUSH0
    RETURN
    INVALID
    PUSH1 0x80
    PUSH1 0x40
    MSTORE
    CALLVALUE
    DUP1
    ISZERO
    PUSH1 0x0e
    JUMPI
    PUSH0
    DUP1
    REVERT
    JUMPDEST
    POP
    PUSH1 0x04
    CALLDATASIZE
    LT
    PUSH1 0x30
    JUMPI
    PUSH0
    CALLDATALOAD
    PUSH1 0xe0
    SHR
    DUP1
    PUSH4 0xcdfead2e
    EQ
    PUSH1 0x34
    JUMPI
    DUP1
    PUSH4 0xe026c017
    EQ
    PUSH1 0x45
    JUMPI
    JUMPDEST
    PUSH0
    DUP1
    REVERT
    JUMPDEST
    PUSH1 0x43
    PUSH1 0x3f
    CALLDATASIZE
    PUSH1 0x04
    PUSH1 0x59
    JUMP
    JUMPDEST
    PUSH0
    SSTORE
    JUMP
    JUMPDEST
    STOP
    JUMPDEST
    PUSH0
    SLOAD
    PUSH1 0x40
    MLOAD
    SWAP1
    DUP2
    MSTORE
    PUSH1 0x20
    ADD
    PUSH1 0x40
    MLOAD
    DUP1
    SWAP2
    SUB
    SWAP1
    RETURN
    JUMPDEST
    PUSH0
    PUSH1 0x20
    DUP3
    DUP5
    SUB
    SLT
    ISZERO
    PUSH1 0x68
    JUMPI
    PUSH0
    DUP1
    REVERT
    JUMPDEST
    POP
    CALLDATALOAD
    SWAP2
    SWAP1
    POP
    JUMP
    INVALID
    LOG2
    PUSH5 0x6970667358
    INVALID
    SLT
    KECCAK256
    INVALID
    ADD
    INVALID
    PUSH13 0x40d0ed98f16c7769ffde7109d5
    INVALID
    SWAP16
    SWAP14
    INVALID
    INVALID
    BALANCE
    PUSH23 0x9a77032ceb92497a64736f6c63430008140033
```

</details>

```js
JUMPDEST      // [msg.value]
POP           // []
PUSH1 0xa5    // [0xa5]
DUP1          // [0xa5, 0xa5]
PUSH2 0x001b  // [0x001b, 0xa5, 0xa5]
PUSH0         // [0x00, 0x001b, 0xa5, 0xa5]
CODECOPY      // ???
PUSH0
RETURN
INVALID
```
The first several opcodes are examples of things we've seen before. Without getting into the specifics of what the data being added to the stack is, we can easily follow along with how the stack is being manipulated.

Now, what this `codecopy` do?

![CODECOPY1](images/CODECOPY1.png)

Here's our stack input:

* `destOffset`: byte offset in the memory where the result will be copied - for us we've set 0x00, so we're starting at the beginning of memory

* `offset`: byte offset in the code to copy - where in the code being copied, do we start copying? The value in our stack is 0x001b.
  
* `size`: byte size to copy - how much of the code to copy into memory. The value in our stack is 0xa5.

```bash
$ cast to-base 0x001b dec
output: 27
```
This is literally saying 'start my copy at the 27th opcode of the code being copied'.

This is where the `runtime` bytecode begins and it is omitting the `creation code` seen at the start of the deployment! The copy will begin immediately after the `INVALID` opcode coming up.

* `size`: byte size to copy - how much of the code to copy into memory. The value in our stack is 0xa5.

```bash
$ cast to-base 0xa5 dec
output: 165
```

What we're passing turns out to bed 165 bytes of data, which represents the rest of our contract. Once that's copied into memory we can continue along with our next opcodes...

```js
JUMPDEST      // [msg.value]
POP           // []
PUSH1 0xa5    // [0xa5]
DUP1          // [0xa5, 0xa5]
PUSH2 0x001b  // [0x001b, 0xa5, 0xa5]
PUSH0         // [0x00, 0x001b, 0xa5, 0xa5]
CODECOPY      // [0xa5]   Memory: [Runtime Code]
PUSH0         // [0x00, 0xa5] Memory: [Runtime Code]
RETURN        // []
INVALID       // []
```
After copying our `runtime code` to memory we `PUSH0` and call `RETURN`.

![CODECOPY2](images/CODECOPY2.png)

`RETURN` takes a bytes offset and a size to be returned from memory. We're passing 0x00 and 0xa5 which represents the whole size of the `runtime code` we've copied into memory. This is what our transaction is returning and is being copied to the blockchain!

The astute among you may be asking - *What about the CREATE and CREATE2 opcodes? Shouldn't they be called to save a contract on chain?* - The short answer is, there are a few ways to save a contract to the blockchain.

`CREATE`/`CREATE2` are used by contracts to create other contracts. Another way to create a contract on chain is by passing `nil` in the `to` field of a transaction, which is what's done through the `RETURN` method we're leveraging here.

#### New Powers Unlocked

*How necessary is the free memory pointer? Isn't it more gas efficient to omit it?*
```js
PUSH1 0x80
PUSH1 0x40
MSTORE
```
**YES**! Arguably it is, and you could write things such that it's not included.

*Doesn't it save gas to not check msg.value on creation?*
```js
CALLVALUE
DUP1
ISZERO
PUSH1 0x0e
JUMPI
PUSH0
DUP1
REVERT
```
**Yes**! Technically it does. In fact, you can check by adding this to contract `HorseStore.sol` and see for yourself, this check will actually be removed from the bytecode!

```solidity
constructor() payable {}
```
>**_Note_**: Just because it saves gas, doesn't mean it's the best choice. The msg.value check brings some valuable security functionality such as not accidentally locking a bunch of funds on contract creation. Consider your optimizations carefully!

There are all sorts of optimizations that will spring to mind the more familiar you become with the deeper workings of the EVM and opcodes.

## Runtime Code

<details>
<summary>Opcode</summary>

```js
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE ✅
    DUP1 ✅
    ISZERO ✅
    PUSH1 0x0e ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    PUSH1 0xa5 ✅
    DUP1 ✅
    PUSH2 0x001b ✅
    PUSH0 ✅
    CODECOPY ✅
    PUSH0 ✅
    RETURN ✅
    INVALID ✅
​
    PUSH1 0x80      //<---- We are here!
    PUSH1 0x40
    MSTORE
    CALLVALUE
    DUP1
    ISZERO
    PUSH1 0x0e
    JUMPI
    PUSH0
    DUP1
    REVERT
    JUMPDEST
    POP
    PUSH1 0x04
    CALLDATASIZE
    LT
    PUSH1 0x30
    JUMPI
    PUSH0
    CALLDATALOAD
    PUSH1 0xe0
    SHR
    DUP1
    PUSH4 0xcdfead2e
    EQ
    PUSH1 0x34
    JUMPI
    DUP1
    PUSH4 0xe026c017
    EQ
    PUSH1 0x45
    JUMPI
    JUMPDEST
    PUSH0
    DUP1
    REVERT
    JUMPDEST
    PUSH1 0x43
    PUSH1 0x3f
    CALLDATASIZE
    PUSH1 0x04
    PUSH1 0x59
    JUMP
    JUMPDEST
    PUSH0
    SSTORE
    JUMP
    JUMPDEST
    STOP
    JUMPDEST
    PUSH0
    SLOAD
    PUSH1 0x40
    MLOAD
    SWAP1
    DUP2
    MSTORE
    PUSH1 0x20
    ADD
    PUSH1 0x40
    MLOAD
    DUP1
    SWAP2
    SUB
    SWAP1
    RETURN
    JUMPDEST
    PUSH0
    PUSH1 0x20
    DUP3
    DUP5
    SUB
    SLT
    ISZERO
    PUSH1 0x68
    JUMPI
    PUSH0
    DUP1
    REVERT
    JUMPDEST
    POP
    CALLDATALOAD
    SWAP2
    SWAP1
    POP
    JUMP
    INVALID
    LOG2
    PUSH5 0x6970667358
    INVALID
    SLT
    KECCAK256
    INVALID
    ADD
    INVALID
    PUSH13 0x40d0ed98f16c7769ffde7109d5
    INVALID
    SWAP16
    SWAP14
    INVALID
    INVALID
    BALANCE
    PUSH23 0x9a77032ceb92497a64736f6c63430008140033
```
</details>

This section of code is the `runtime code` this is what is copied to the blockchain and represents the entry point of all calls sent to its address.

```js
// Free Memory Pointer
PUSH1 0x80
PUSH1 0x40
MSTORE
​
//msg.value check
CALLVALUE    // [msg.value]
DUP1         // [msg.value, msg.value]
ISZERO       // [msg.value == 0, msg.value]
PUSH1 0x0e   // [0x0e, msg.value == 0, msg.value]
JUMPI        // [msg.value]
// Jump to "continue!" if msg.value == 0
​
PUSH0        // [0x00, msg.value]
DUP1         // [0x00, 0x00, msg.value]
REVERT       // []
​
// If msg.value == 0, start here!
// continue!
JUMPDEST
POP
```
These chunks should look familiar now!

The first three codes are Solidity's `free memory pointer` again!. From there we see another chunk we've seen before - the `msg.value` check.

The Solidity compiler is smart enough to check all the functions within a contract and determine if any of them are payable. If none of a contract's functions are payable, any calldata sent to the contract's runtime code will be checked for value and the transaction will revert if any is found!

#### Function Selector Size Check

<details>
<summary> Opcode </summary>

```js
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE ✅
    DUP1 ✅
    ISZERO ✅
    PUSH1 0x0e ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    PUSH1 0xa5 ✅
    DUP1 ✅
    PUSH2 0x001b ✅
    PUSH0 ✅
    CODECOPY ✅
    PUSH0 ✅
    RETURN ✅
    INVALID ✅
​
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE ✅
    DUP1 ✅
    ISZERO ✅
    PUSH1 0x0e ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST      //<---- We are Here!
    POP
    PUSH1 0x04
    CALLDATASIZE
    LT
    PUSH1 0x30
    JUMPI
    PUSH0
    CALLDATALOAD
    PUSH1 0xe0
    SHR
    DUP1
    PUSH4 0xcdfead2e
    EQ
    PUSH1 0x34
    JUMPI
    DUP1
    PUSH4 0xe026c017
    EQ
    PUSH1 0x45
    JUMPI
    JUMPDEST
    PUSH0
    DUP1
    REVERT
    JUMPDEST
    PUSH1 0x43
    PUSH1 0x3f
    CALLDATASIZE
    PUSH1 0x04
    PUSH1 0x59
    JUMP
    JUMPDEST
    PUSH0
    SSTORE
    JUMP
    JUMPDEST
    STOP
    JUMPDEST
    PUSH0
    SLOAD
    PUSH1 0x40
    MLOAD
    SWAP1
    DUP2
    MSTORE
    PUSH1 0x20
    ADD
    PUSH1 0x40
    MLOAD
    DUP1
    SWAP2
    SUB
    SWAP1
    RETURN
    JUMPDEST
    PUSH0
    PUSH1 0x20
    DUP3
    DUP5
    SUB
    SLT
    ISZERO
    PUSH1 0x68
    JUMPI
    PUSH0
    DUP1
    REVERT
    JUMPDEST
    POP
    CALLDATALOAD
    SWAP2
    SWAP1
    POP
    JUMP
    INVALID
    LOG2
    PUSH5 0x6970667358
    INVALID
    SLT
    KECCAK256
    INVALID
    ADD
    INVALID
    PUSH13 0x40d0ed98f16c7769ffde7109d5
    INVALID
    SWAP16
    SWAP14
    INVALID
    INVALID
    BALANCE
    PUSH23 0x9a77032ceb92497a64736f6c63430008140033
```

</details>

Here, something new we will see,

```js
JUMPDEST       // [msg.value]
POP            // []
PUSH1 0x04     // [0x04]
CALLDATASIZE   // [calldata_size, 0x04]
LT             //
```

Continuing from our `JUMPDEST` (this is if `msg.value == 0`), we are then clearing our stack with `POP`. Next we push `0x04` to our stack with `PUSH1`, we'll see why soon. Then we execute an opcode we haven't seen before. `CALLDATASIZE`.

![function-selector-size-check1](images/function-selector-size-check1.png)

We can see that this opcode takes no stack input, but the stack output is the byte size of the calldata. A couple examples:

If calldata = 0x04

    * CALLDATASIZE = 0x01

if calldata = 0x05284a06

    * CALLDATASIZE = 0x04

We then hit another new opcode `LT` this stands for `less than`.

![function-selector-size-check2](images/function-selector-size-check2.png)

The LT opcode will return 1 if the top item of the stack is less than the second from top item in the stack. Functionally, this is checking the calldata being received is long enough to satisfy the required length of a contracts function selector (4 bytes).

```js
JUMPDEST       // [msg.value]
POP            // []
PUSH1 0x04     // [0x04]
CALLDATASIZE   // [calldata_size, 0x04]
LT             // [calldata_size < 0x04]
PUSH1 0x30     // [0x30, calldata_size <0x04]
JUMPI          // []
​
PUSH0
CALLDATALOAD
```

After our stack has the `LT` conditional, we're then pushing the program counter (effectively our `JUMPDEST`) and executing the `JUMPI` code. This is going to jump our execution to after our `function dispatcher`:

```js
PUSH1 0x30        // [0x30, calldata_size < 0x04]
JUMPI             // []
// if calldata_size < 0x04, Jump to 0x30
​
PUSH0
CALLDATALOAD
PUSH1 0xe0
SHR
DUP1
PUSH4 0xcdfead2e
EQ
PUSH1 0x34
JUMPI
DUP1
PUSH4 0xe026c017
EQ
PUSH1 0x45
JUMPI
​
// this JUMPDEST is 0x30
JUMPDEST          // []
PUSH0             // [0x00]
DUP1              // [0x00, 0x00]
REVERT            // []
```

The summarize all this, we're checking our `CALLDATASIZE`, if it is less than the size of a `function selector` we are jumping our execution to the `0x30` offset and reverting the transaction.

The Solidity compiler again is smart enough to know if a contract possesses a `fallback` function and how to handle `calldata` that can't be processed by a contract's functions by reverting the call when the `calldata` passed is less then 4 bytes long.

#### Solidity's Function Dispatcher

The next chunk of opcodes we come across is going to represent Solidity's function dispatcher. Let's go through how it works together.

<details>
<summary> Opcodes </summary>

```js
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE ✅
    DUP1 ✅
    ISZERO ✅
    PUSH1 0x0e ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    PUSH1 0xa5 ✅
    DUP1 ✅
    PUSH2 0x001b ✅
    PUSH0 ✅
    CODECOPY ✅
    PUSH0 ✅
    RETURN ✅
    INVALID ✅
​
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE ✅
    DUP1 ✅
    ISZERO ✅
    PUSH1 0x0e ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    PUSH1 0x04 ✅
    CALLDATASIZE ✅
    LT ✅
    PUSH1 0x30 ✅
    JUMPI ✅
    PUSH0            //<--- We are here!
    CALLDATALOAD
    PUSH1 0xe0
    SHR
    DUP1
    PUSH4 0xcdfead2e
    EQ
    PUSH1 0x34
    JUMPI
    DUP1
    PUSH4 0xe026c017
    EQ
    PUSH1 0x45
    JUMPI
​
    JUMPDEST ✅
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST
    PUSH1 0x43
    PUSH1 0x3f
    CALLDATASIZE
    PUSH1 0x04
    PUSH1 0x59
    JUMP
    JUMPDEST
    PUSH0
    SSTORE
    JUMP
    JUMPDEST
    STOP
    JUMPDEST
    PUSH0
    SLOAD
    PUSH1 0x40
    MLOAD
    SWAP1
    DUP2
    MSTORE
    PUSH1 0x20
    ADD
    PUSH1 0x40
    MLOAD
    DUP1
    SWAP2
    SUB
    SWAP1
    RETURN
    JUMPDEST
    PUSH0
    PUSH1 0x20
    DUP3
    DUP5
    SUB
    SLT
    ISZERO
    PUSH1 0x68
    JUMPI
    PUSH0
    DUP1
    REVERT
    JUMPDEST
    POP
    CALLDATALOAD
    SWAP2
    SWAP1
    POP
    JUMP
    INVALID
    LOG2
    PUSH5 0x6970667358
    INVALID
    SLT
    KECCAK256
    INVALID
    ADD
    INVALID
    PUSH13 0x40d0ed98f16c7769ffde7109d5
    INVALID
    SWAP16
    SWAP14
    INVALID
    INVALID
    BALANCE
    PUSH23 0x9a77032ceb92497a64736f6c63430008140033
```

</details>

```js
PUSH0 0x00        // [0x00]
CALLDATALOAD      // [CALLDATA_32BYTES]
PUSH1 0xe0        // [0xe0, CALLDATA_32BYTES]
SHR               // [calldata[0:4]] // function selector
DUP1              // [func_selector, func_selector]
PUSH4 0xcdfead2e  // [0xcdfead2e, func_selector, func_selector]
EQ                // [0xcdfead2e == func_selector, func_selector]
PUSH1 0x34        // [0x34, 0xcdfead2e == func_selector, func_selector]
JUMPI             // [func_selector]
```

So what's this doing? We're pushing `0x00` to the stack and executing `CALLDATALOAD`, we've seen this one before. It takes a bytes offset from the top of our stack (0x00) and adds to our stack 32 Bytes of calldata beginning at the offset.

We next execute a right shift with `SHR`. If we recall, it takes an amount to shift and the data to be shifted. `cast to-base 0xe0 dec` will tell us we're shifting our `CALLDATA_32BYTES` 224 bits (28 Bytes) to the right. This is going to leave the first 4 bytes of our `calldata`, on the stack - our `function selector`.

What remains will look something like this:

```bash
0x0000000000000000000000000000000000000000000000000000000xcdfead2e
```
In Solidity the function dispatching is all done under the hood, we didn't have to code any of this, like we have to with Huff.

The next chunk should also look familiar,  

**Update Number of Horses**

```js
PUSH4 0xcdfead2e  // [0xcdfead2e, func_selector, func_selector]
EQ                // [0xcdfead2e == func_selector, func_selector]
PUSH1 0x34        // [0x34, 0xcdfead2e == func_selector, func_selector]
JUMPI             // [func_selector]
// if func_selector == 0xcdfead2e jump to set_number_of_horses
```

We're pushing our known function selector to the stack (this is our `updateNumberOfHorses()` function!), and then comparing it to the `calldata` `function selector` to see if there's a match.

We then push a program counter/`JUMPDEST` to the stack and execute `JUMPI`, jumping to that function's logic if `0xcdfead2e == func_selector`.

Next function,  
**Read Number of Horses**  

```js
JUMPI             // [func_selector]
// if func_selector == 0xcdfead2e jump to set_number_of_horses
​
DUP1              // [func_selector, func_selector]
PUSH4 0xe026c017  // [0xe026c017, func_selector, func_selector]
EQ                // [0xe026c017 == func_selector, func_selector]
PUSH1 0x45        // [0x45, 0xe026c017 == func_selector, func_selector]
JUMPI             // [func_selector]
```

Basically the same process is being followed for the second function of our Solidity contract.

* Duplicate the `function selector` from `calldata`

* Push our known `function selector` (0xe026c017 `readNumberOfHorses()`)

* Use `EQ` to determine if they are equal

* Push a program counter/`JUMPDEST` to the stack

* `JUMPI` to the `JUMPDEST` if the calldata function selector and the known `function selector` are equal.

Something to note here - In the `function dispatcher` we wrote in Huff, we recognized that our second check wouldn't require duplicating the func_selector again. Solidity however does still perform this duplication! This is a potential gas optimization we've found already!

If a `function selector` isn't found during this dispatch, we can see we've returned to this revert block we used earlier:
```js
JUMPDEST 
PUSH0 
DUP1 
REVERT 
```
This will prevent calls to our contract from executing arbitrary code if a `function selector` match isn't found.

Keep moving soldier!

<details>
<summary>Opcodes</summary>

```js
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE ✅
    DUP1 ✅
    ISZERO ✅
    PUSH1 0x0e ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    PUSH1 0xa5 ✅
    DUP1 ✅
    PUSH2 0x001b ✅
    PUSH0 ✅
    CODECOPY ✅
    PUSH0 ✅
    RETURN ✅
    INVALID ✅
​
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE ✅
    DUP1 ✅
    ISZERO ✅
    PUSH1 0x0e ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    PUSH1 0x04 ✅
    CALLDATASIZE ✅
    LT ✅
    PUSH1 0x30 ✅
    JUMPI ✅
​
    PUSH0 ✅
    CALLDATALOAD ✅
    PUSH1 0xe0 ✅
    SHR ✅
​
    DUP1 ✅
    PUSH4 0xcdfead2e ✅
    EQ ✅
    PUSH1 0x34 ✅
    JUMPI ✅
​
    DUP1
    PUSH4 0xe026c017
    EQ
    PUSH1 0x45
    JUMPI
​
    JUMPDEST ✅
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST      // <--- We are here!
    PUSH1 0x43
    PUSH1 0x3f
    CALLDATASIZE
    PUSH1 0x04
    PUSH1 0x59
    JUMP
    JUMPDEST
    PUSH0
    SSTORE
    JUMP
    JUMPDEST
    STOP
    JUMPDEST
    PUSH0
    SLOAD
    PUSH1 0x40
    MLOAD
    SWAP1
    DUP2
    MSTORE
    PUSH1 0x20
    ADD
    PUSH1 0x40
    MLOAD
    DUP1
    SWAP2
    SUB
    SWAP1
    RETURN
    JUMPDEST
    PUSH0
    PUSH1 0x20
    DUP3
    DUP5
    SUB
    SLT
    ISZERO
    PUSH1 0x68
    JUMPI
    PUSH0
    DUP1
    REVERT
    JUMPDEST
    POP
    CALLDATALOAD
    SWAP2
    SWAP1
    POP
    JUMP
    INVALID
    LOG2
    PUSH5 0x6970667358
    INVALID
    SLT
    KECCAK256
    INVALID
    ADD
    INVALID
    PUSH13 0x40d0ed98f16c7769ffde7109d5
    INVALID
    SWAP16
    SWAP14
    INVALID
    INVALID
    BALANCE
    PUSH23 0x9a77032ceb92497a64736f6c63430008140033
```

</details>

```js

JUMPDEST      // [func_selector]
PUSH1 0x43    // [0x43, func_selector]
PUSH1 0x3f    // [0x3f, 0x43, func_selector]
CALLDATASIZE  // [calldata_size, 0x3f, 0x43, func_selector]
PUSH1 0x04    // [0x04, calldata_size, 0x3f 0x43, func_selector]
PUSH1 0x59    // [0x59, 0x04, calldata_size, 0x3f, 0x43, func_selector]
JUMP          // [0x04, calldata_size, 0x3f, 0x43, func_selector]
```

Now, this looks like we're pushing a bunch of random things to the stack and then calling a JUMP. That's kind of true, but things will seem less random soon, haha! Let's look at JUMP since we've never seen it used before.

![setting-up-jumpdest-program-counters1](images/setting-up-jumpdest-program-counters1.png)   


`JUMP` takes the top item of our stack and continues our execution from that bytes offset location. This chunk of code represents our `updateHorseNumber jump dest 1`. When we reach the `JUMP` operation on this chunk.

Take my word for it, for now, but `0x59` as a bytes offset means the next code to execute pertaining to this function is going to be all the way down at:

```js
// updateNumberOfHorses jump dest 2
JUMPDEST
PUSH0
PUSH1 0x20
DUP3
DUP5
SUB
SLT
ISZERO
PUSH1 0x68
JUMPI
PUSH0
DUP1
REVERT
```

This is our `updateNumberOfHorses() jump dest 2`. A great way to determine these jump destinations would be to copy your opcodes into the [evm.codes playground](https://www.evm.codes/playground) and reference the locations jumped when stepping through the execution.

#### Checking Call Data Size

<details>
<summary> Opcodes </summary>

```js
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE ✅
    DUP1 ✅
    ISZERO ✅
    PUSH1 0x0e ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    PUSH1 0xa5 ✅
    DUP1 ✅
    PUSH2 0x001b ✅
    PUSH0 ✅
    CODECOPY ✅
    PUSH0 ✅
    RETURN ✅
    INVALID ✅
​
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE ✅
    DUP1 ✅
    ISZERO ✅
    PUSH1 0x0e ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    PUSH1 0x04 ✅
    CALLDATASIZE ✅
    LT ✅
    PUSH1 0x30 ✅
    JUMPI ✅
​
    PUSH0 ✅
    CALLDATALOAD ✅
    PUSH1 0xe0 ✅
    SHR ✅
​
    DUP1 ✅
    PUSH4 0xcdfead2e ✅
    EQ ✅
    PUSH1 0x34 ✅
    JUMPI ✅
​
    DUP1
    PUSH4 0xe026c017
    EQ
    PUSH1 0x45
    JUMPI
​
    JUMPDEST ✅
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    PUSH1 0x43 ✅
    PUSH1 0x3f ✅
    CALLDATASIZE ✅
    PUSH1 0x04 ✅
    PUSH1 0x59 ✅
    JUMP ✅
​
    JUMPDEST
    PUSH0
    SSTORE
    JUMP
    JUMPDEST
    STOP
    JUMPDEST
    PUSH0
    SLOAD
    PUSH1 0x40
    MLOAD
    SWAP1
    DUP2
    MSTORE
    PUSH1 0x20
    ADD
    PUSH1 0x40
    MLOAD
    DUP1
    SWAP2
    SUB
    SWAP1
    RETURN
​
    JUMPDEST    //<--- We are here!
    PUSH0
    PUSH1 0x20
    DUP3
    DUP5
    SUB
    SLT
    ISZERO
    PUSH1 0x68
    JUMPI
    PUSH0
    DUP1
    REVERT
    JUMPDEST
    POP
    CALLDATALOAD
    SWAP2
    SWAP1
    POP
    JUMP
    INVALID
    LOG2
    PUSH5 0x6970667358
    INVALID
    SLT
    KECCAK256
    INVALID
    ADD
    INVALID
    PUSH13 0x40d0ed98f16c7769ffde7109d5
    INVALID
    SWAP16
    SWAP14
    INVALID
    INVALID
    BALANCE
    PUSH23 0x9a77032ceb92497a64736f6c63430008140033
```

</details>

Ok, so what happens in our code when we reach jump dest 2?

```js
// updateNumberOfHorses jump dest 2
JUMPDEST     // [0x04, calldata_size, 0x3f, 0x43, func_selector]
PUSH0        // [0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
PUSH1 0x20   // [0x20, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
DUP3         // [0x04, 0x20, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
DUP5         // [calldata_size, 0x04, 0x20, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
SUB          // [(calldata_size - 0x04), 0x20, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
SLT          // [(calldata_size - 0x04) < 0x20, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
ISZERO       // [((calldata_size - 0x04) < 0x20) == 0, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
PUSH1 0x68   // [0x68, ((calldata_size - 0x04) < 0x20) == 0, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
JUMPI        // [0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
```

Our stack is getting a little crazy, but each step should be pretty clear to us, we `PUSH0`, then `PUSH1 0x20` (0x20 == 32, this is important to know!) Then we reach `DUP3`, which we can speculate about, but haven't actually seen. Here's what [evm.codes](https://www.evm.codes/#34?fork=cancun) has to say:

![checking-call-data-size1](images/checking-call-data-size1.png)  

In essence the `DUP3` opcode is taking the third item from the top of the stack and duplicating it, adding this copy to the top of the stack. Given this, what do you think `DUP5` does?

![checking-call-data-size2](images/checking-call-data-size2.png)

Shocking, I know.

Two more new Opcodes! here they come...

`SUB` is quite simply - subtraction. It's going to take the top item of our stack and subtract from it the second from top item in our stack.

![checking-call-data-size3](images/checking-call-data-size3.png)

`SLT` is `signed less than` and compares two signed integer values, returning 1 if the top item of our stack is less than the second from top item in our stack and returning 0 otherwise.

![checking-call-data-size4](images/checking-call-data-size4.png)

We can see the steps, but what are these operations actually doing?

Well, when we `DUP3` > `DUP5` we are setting up an assessment of our `calldata` by then calling `SUB` we're performing the operation `calldata_size - 0x04` which gives us a number which represents if our calldata was greater than 4 bytes in size - remember 4 bytes is the size of our `function selector`.


The next operation is `SLT` and here's where `0x20` being 32 is important.

We compare the result of calldata_size - 0x04 with 0x20. So we're asking:

*If we remove what we expect to be the size of a function selector, is the remaining calldata less than 32 bytes?*

This check is going to assure that calldata being passed to this function is greater than 32 bytes (which is what a uint256 parameter would be!). We then call `ISZERO` and `PUSH1 0x68`, and finally `JUMPI` if the calldata is the appropriate size.

```js
DUP3         // [0x04, 0x20, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
DUP5         // [calldata_size, 0x04, 0x20, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
SUB          // [(calldata_size - 0x04), 0x20, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
SLT          // [(calldata_size - 0x04) < 0x20, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
ISZERO       // [((calldata_size - 0x04) < 0x20) == 0, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
PUSH1 0x68   // [0x68, ((calldata_size - 0x04) < 0x20) == 0, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
JUMPI        // [0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
// Jump to jump dest 3 if there is more calldata than function selector + 0x20!
```
If the calldata received, less the size of the function selector is not 32 bytes in size, execution won't jump and we see what happens next - a revert block!

```js
JUMPI; // [0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
​
PUSH0; // [0x00, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
DUP1; // [0x00, 0x00, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
REVERT; // []
```

<details>
<summary>Opcodes</summary>

```js
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE ✅
    DUP1 ✅
    ISZERO ✅
    PUSH1 0x0e ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    PUSH1 0xa5 ✅
    DUP1 ✅
    PUSH2 0x001b ✅
    PUSH0 ✅
    CODECOPY ✅
    PUSH0 ✅
    RETURN ✅
    INVALID ✅
​
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE ✅
    DUP1 ✅
    ISZERO ✅
    PUSH1 0x0e ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    PUSH1 0x04 ✅
    CALLDATASIZE ✅
    LT ✅
    PUSH1 0x30 ✅
    JUMPI ✅
​
    PUSH0 ✅
    CALLDATALOAD ✅
    PUSH1 0xe0 ✅
    SHR ✅
​
    DUP1 ✅
    PUSH4 0xcdfead2e ✅
    EQ ✅
    PUSH1 0x34 ✅
    JUMPI ✅
​
    DUP1 ✅
    PUSH4 0xe026c017 ✅
    EQ ✅
    PUSH1 0x45 ✅
    JUMPI ✅
​
    JUMPDEST ✅
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    PUSH1 0x43 ✅
    PUSH1 0x3f ✅
    CALLDATASIZE ✅
    PUSH1 0x04 ✅
    PUSH1 0x59 ✅
    JUMP ✅
​
    JUMPDEST
    PUSH0
    SSTORE
    JUMP
    JUMPDEST
    STOP
    JUMPDEST
    PUSH0
    SLOAD
    PUSH1 0x40
    MLOAD
    SWAP1
    DUP2
    MSTORE
    PUSH1 0x20
    ADD
    PUSH1 0x40
    MLOAD
    DUP1
    SWAP2
    SUB
    SWAP1
    RETURN
​
    JUMPDEST ✅
    PUSH0 ✅
    PUSH1 0x20 ✅
    DUP3 ✅
    DUP5 ✅
    SUB ✅
    SLT ✅
    ISZERO ✅
    PUSH1 0x68 ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST // <-- We are here!
    POP
    CALLDATALOAD
    SWAP2
    SWAP1
    POP
    JUMP
    INVALID
    LOG2
    PUSH5 0x6970667358
    INVALID
    SLT
    KECCAK256
    INVALID
    ADD
    INVALID
    PUSH13 0x40d0ed98f16c7769ffde7109d5
    INVALID
    SWAP16
    SWAP14
    INVALID
    INVALID
    BALANCE
    PUSH23 0x9a77032ceb92497a64736f6c63430008140033
```

</details>

let's keep our momentum and look at the next chunk at jump dest 3.

```js
JUMPDEST; // [0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
POP; // [0x04, calldata_size, 0x3f, 0x43, func_selector]
CALLDATALOAD; // [CALLDATA[4:], calldata_size, 0x3f, 0x43, func_selector]
SWAP2;
SWAP1;
POP;
JUMP;
```

The first thing we do at jump dest 3 is execute `POP`. This just removes the top item of our stack `0x00`. We then perform `CALLDATALOAD`, which we've seen before.

`CALLDATALOAD` takes a bytes offset as a stack input, and outputs 32 Bytes of data from our calldata, starting at the bytes offset.

In our example, we're providing 0x04 (the size of our `function selector`) and adding our calldata, less this `function selector`, to the top of our stack.

Now we see a new opcode, `SWAP2`!

![sstoreing-our-value1](images/sstoreing-our-value1.png)

SWAP2 simply exchanges the position with the top item of our stack, with the 3rd item from the top of our stack.  

This is going to make our stack look something like this:

```js
CALLDATALOAD; // [CALLDATA[4:], calldata_size, 0x3f, 0x43, func_selector]
SWAP2; // [0x3f, calldata_size, CALLDATA[4:], 0x43, func_selector]
SWAP1; // [calldata_size, 0x3f, CALLDATA[4:], 0x43, func_selector]
POP; // [0x3f, CALLDATA[4:], 0x43, func_selector]
JUMP; // [CALLDATA[4:], 0x43, func_selector]
```
And, given what we've seen with `SWAP2`, I'm sure we can speculate what `SWAP1` is going to do! That's right, it will swap the top item of our stack with the second from the top (or first index) item.

Next we `POP` our `calldata_size` off of our stack and then call `JUMP`. The `JUMPDEST` is going to be what's at the top of our stack currently, which is `0x3f`, and we're bringing our `calldata` with us!

Look at our updated opcode list to see where we've jumped to now, we're about to finally call `SSTORE` to save our new horse number to storage!

<details>
<summary>Opcode</summary>

```js
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE ✅
    DUP1 ✅
    ISZERO ✅
    PUSH1 0x0e ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    PUSH1 0xa5 ✅
    DUP1 ✅
    PUSH2 0x001b ✅
    PUSH0 ✅
    CODECOPY ✅
    PUSH0 ✅
    RETURN ✅
    INVALID ✅
​
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE ✅
    DUP1 ✅
    ISZERO ✅
    PUSH1 0x0e ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    PUSH1 0x04 ✅
    CALLDATASIZE ✅
    LT ✅
    PUSH1 0x30 ✅
    JUMPI ✅
​
    PUSH0 ✅
    CALLDATALOAD ✅
    PUSH1 0xe0 ✅
    SHR ✅
​
    DUP1 ✅
    PUSH4 0xcdfead2e ✅
    EQ ✅
    PUSH1 0x34 ✅
    JUMPI ✅
​
    DUP1
    PUSH4 0xe026c017
    EQ
    PUSH1 0x45
    JUMPI
​
    JUMPDEST ✅
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    PUSH1 0x43 ✅
    PUSH1 0x3f ✅
    CALLDATASIZE ✅
    PUSH1 0x04 ✅
    PUSH1 0x59 ✅
    JUMP ✅
​
    JUMPDEST    // <---- We are here!
    PUSH0
    SSTORE
    JUMP
    JUMPDEST
    STOP
    JUMPDEST
    PUSH0
    SLOAD
    PUSH1 0x40
    MLOAD
    SWAP1
    DUP2
    MSTORE
    PUSH1 0x20
    ADD
    PUSH1 0x40
    MLOAD
    DUP1
    SWAP2
    SUB
    SWAP1
    RETURN
​
    JUMPDEST ✅
    PUSH0 ✅
    PUSH1 0x20 ✅
    DUP3 ✅
    DUP5 ✅
    SUB ✅
    SLT ✅
    ISZERO ✅
    PUSH1 0x68 ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    CALLDATALOAD ✅
    SWAP2 ✅
    SWAP1 ✅
    POP ✅
    JUMP ✅
    INVALID ✅
​
    LOG2
    PUSH5 0x6970667358
    INVALID
    SLT
    KECCAK256
    INVALID
    ADD
    INVALID
    PUSH13 0x40d0ed98f16c7769ffde7109d5
    INVALID
    SWAP16
    SWAP14
    INVALID
    INVALID
    BALANCE
    PUSH23 0x9a77032ceb92497a64736f6c63430008140033
```
</details>

From jump dest 4, we're able to finally save our value to storage, but we've only been able to here if:

1. Our `function selector` matched and our function was dispatched

2. We passed the `msg.value` check

3. Our `calldata` was long enough to possibly include a valid value for storage (32 bytes)

4. we've isolated our passed parameter data from our total `calldata`

```js
JUMPDEST; // [CALLDATA[4:], 0x43, func_selector]
PUSH0; // [0x00, CALLDATA[4:], 0x43, func_selector]
SSTORE; // [0x43, func_selector]     // Storage Slot 0: [CALLDATA[4:]]
JUMP; // [func_selector]           // Storage Slot 0: [CALLDATA[4:]]
​
JUMPDEST;
STOP;
```
Here we can see we're using `PUSH0` and calling `SSTORE`. This takes the `0x00` as our storage slot, and stores the data from the second item in our stack at that location.

We're finally calling `JUMP` to our final destination `0x43`.

This final chunk of this transaction simply ends execution.

#### updateHorseNumber Recap

<details>
<summary>Opcodes</summary>

```js
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE ✅
    DUP1 ✅
    ISZERO ✅
    PUSH1 0x0e ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    PUSH1 0xa5 ✅
    DUP1 ✅
    PUSH2 0x001b ✅
    PUSH0 ✅
    CODECOPY ✅
    PUSH0 ✅
    RETURN ✅
    INVALID ✅
​
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE ✅
    DUP1 ✅
    ISZERO ✅
    PUSH1 0x0e ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    PUSH1 0x04 ✅
    CALLDATASIZE ✅
    LT ✅
    PUSH1 0x30 ✅
    JUMPI ✅
​
    PUSH0 ✅
    CALLDATALOAD ✅
    PUSH1 0xe0 ✅
    SHR ✅
​
    DUP1 ✅
    PUSH4 0xcdfead2e ✅
    EQ ✅
    PUSH1 0x34 ✅
    JUMPI ✅
​
    DUP1
    PUSH4 0xe026c017
    EQ
    PUSH1 0x45
    JUMPI
​
    JUMPDEST ✅
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    PUSH1 0x43 ✅
    PUSH1 0x3f ✅
    CALLDATASIZE ✅
    PUSH1 0x04 ✅
    PUSH1 0x59 ✅
    JUMP ✅
​
    JUMPDEST ✅
    PUSH0 ✅
    SSTORE ✅
    JUMP ✅
​
    JUMPDEST ✅
    STOP ✅
​
    JUMPDEST
    PUSH0
    SLOAD
    PUSH1 0x40
    MLOAD
    SWAP1
    DUP2
    MSTORE
    PUSH1 0x20
    ADD
    PUSH1 0x40
    MLOAD
    DUP1
    SWAP2
    SUB
    SWAP1
    RETURN
​
    JUMPDEST ✅
    PUSH0 ✅
    PUSH1 0x20 ✅
    DUP3 ✅
    DUP5 ✅
    SUB ✅
    SLT ✅
    ISZERO ✅
    PUSH1 0x68 ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    CALLDATALOAD ✅
    SWAP2 ✅
    SWAP1 ✅
    POP ✅
    JUMP ✅
    INVALID ✅
​
    LOG2
    PUSH5 0x6970667358
    INVALID
    SLT
    KECCAK256
    INVALID
    ADD
    INVALID
    PUSH13 0x40d0ed98f16c7769ffde7109d5
    INVALID
    SWAP16
    SWAP14
    INVALID
    INVALID
    BALANCE
    PUSH23 0x9a77032ceb92497a64736f6c63430008140033
```

</details>

We just went through the entire execution of the `updateHorseNumber` function, So let's recap what we've learnt.

**Function Dispatch**  

The first thing our contract does is perform a `function dispatch` to determine where our `calldata` should be appropriately sent.

<details>
<summary>Opcode chunk</summary>

```js
DUP1 ✅
PUSH4 0xcdfead2e ✅
EQ ✅
PUSH1 0x34 ✅
JUMPI ✅
​
DUP1 ✅
PUSH4 0xe026c017 ✅
EQ ✅
PUSH1 0x45 ✅
JUMPI ✅
​
JUMPDEST ✅
PUSH0 ✅
DUP1 ✅
REVERT ✅
```
</details>
If calldata doesn't include a function selector which matches the transaction will revert.

**Program Counters**

From here, Solidity is clever enough to prepare our stack with a number of program counters we'll need to jump through as we execute our function call. It also prepares us for our CALLDATASIZE check!

<details>
<summary>Opcode chunk</summary>

```js
JUMPDEST ✅
PUSH1 0x43 ✅
PUSH1 0x3f ✅
CALLDATASIZE ✅
PUSH1 0x04 ✅
PUSH1 0x59 ✅
JUMP ✅
```
</details>

#### CALLDATASIZE Check

Next our execution is going to check our `CALLDATASIZE`. We want to be sure that the data received, when the `function selector` is removed, is still large enough to satisfy the requirements of our function parameter - in this case we need a 32 byte integer or our `CALLDATASIZE - func_selector` to be > `0x20`

```js
JUMPDEST ✅
PUSH0 ✅
PUSH1 0x20 ✅
DUP3 ✅
DUP5 ✅
SUB ✅
SLT ✅
ISZERO ✅
PUSH1 0x68 ✅
JUMPI ✅
```

**Isolating Passed Data**  
If the `calldata` passes this size check, we next jump and isolate the parameter from the `calldata` by loading 32 bytes of `calldata` starting at `0x04`:

```js
JUMPDEST ✅
POP ✅
CALLDATALOAD ✅
SWAP2 ✅
SWAP1 ✅
POP ✅
JUMP ✅
```

**Add Data to Storage**  

Lastly, we take this value and finally store it in storage slot 0 and then stop execution:

```js
JUMPDEST ✅
PUSH0 ✅
SSTORE ✅
JUMP ✅
​
JUMPDEST ✅
STOP ✅
```
That's it! The transaction is done!

It's easy to see at first glance (if you remember back to our Huff implementation), that we wrote much less Huff code. It's clear why this is the case, now, isn't it? We performed many fewer checks and we didn't have to jump around! If we were focused on hyper gas optimized code, we may want to remove some of these checks that Solidity performs - but this is a double edged sword. These checks are often in place for a reason and to protect against potential vulnerabilities and bugs!

#### readNumberOfHorses

<details>
<summary>Opcode</summary>

```js
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE ✅
    DUP1 ✅
    ISZERO ✅
    PUSH1 0x0e ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    PUSH1 0xa5 ✅
    DUP1 ✅
    PUSH2 0x001b ✅
    PUSH0 ✅
    CODECOPY ✅
    PUSH0 ✅
    RETURN ✅
    INVALID ✅
​
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE ✅
    DUP1 ✅
    ISZERO ✅
    PUSH1 0x0e ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    PUSH1 0x04 ✅
    CALLDATASIZE ✅
    LT ✅
    PUSH1 0x30 ✅
    JUMPI ✅
​
    PUSH0 ✅
    CALLDATALOAD ✅
    PUSH1 0xe0 ✅
    SHR ✅
​
    DUP1 ✅
    PUSH4 0xcdfead2e ✅
    EQ ✅
    PUSH1 0x34 ✅
    JUMPI ✅
​
    DUP1
    PUSH4 0xe026c017
    EQ
    PUSH1 0x45
    JUMPI
​
    JUMPDEST ✅
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    PUSH1 0x43 ✅
    PUSH1 0x3f ✅
    CALLDATASIZE ✅
    PUSH1 0x04 ✅
    PUSH1 0x59 ✅
    JUMP ✅
​
    JUMPDEST ✅
    PUSH0 ✅
    SSTORE ✅
    JUMP ✅
​
    JUMPDEST ✅
    STOP ✅
​
    JUMPDEST     //<--- We are here!
    PUSH0
    SLOAD
    PUSH1 0x40
    MLOAD
    SWAP1
    DUP2
    MSTORE
    PUSH1 0x20
    ADD
    PUSH1 0x40
    MLOAD
    DUP1
    SWAP2
    SUB
    SWAP1
    RETURN
​
    JUMPDEST ✅
    PUSH0 ✅
    PUSH1 0x20 ✅
    DUP3 ✅
    DUP5 ✅
    SUB ✅
    SLT ✅
    ISZERO ✅
    PUSH1 0x68 ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    CALLDATALOAD ✅
    SWAP2 ✅
    SWAP1 ✅
    POP ✅
    JUMP ✅
    INVALID ✅
​
    LOG2
    PUSH5 0x6970667358
    INVALID
    SLT
    KECCAK256
    INVALID
    ADD
    INVALID
    PUSH13 0x40d0ed98f16c7769ffde7109d5
    INVALID
    SWAP16
    SWAP14
    INVALID
    INVALID
    BALANCE
    PUSH23 0x9a77032ceb92497a64736f6c63430008140033
```

</details>

So, in order to walk through the execution of a `readNumberOfHorses` call, we'll need to go back to our `function dispatcher`:

```js
DUP1 ✅               // [func_selector, func_selector]
PUSH4 0xcdfead2e ✅   // [0xcdfead2e, func_selector, func_selector]
EQ ✅                 // [0xcdfead2e == func_selector, func_selector]
PUSH1 0x34 ✅         // [0x34, 0xcdfead2e == func_selector, func_selector]
JUMPI ✅              // [func_selector]
​
DUP1
PUSH4 0xe026c017
EQ
PUSH1 0x45
JUMPI
```
How the `function dispatcher` handles calls with our `readNumberOfHorses` function signature is going to be identical to how it handled things for `setNumberOfHorses`.

`DUP1` is used to duplicate the `function selector`, we `PUSH4` the known `function signature` to the stack, then we use `EQ` to check if they are equal.

```js
DUP1               // [func_selector, func_selector]
PUSH4 0xe026c017   // [0xe026c017, func_selector, func_selector]
EQ                 // [0xe026c017 == func_selector, func_selector]
PUSH1 0x45         // [0x45, 0xe026c017 == func_selector, func_selector]
JUMPI              // [func_selector]
```

`PUSH1 0x45` is pushing a `JUMPDEST` to the top of our stack, and finally `JUMPI` is jumping if the `calldata` `function selector` is found to be equal to the known `function selector`.

There's just one `JUMPDEST` for `readNumberOfHorses`, but it's a lot.

```js
JUMPDEST
PUSH0
SLOAD
PUSH1 0x40
MLOAD
SWAP1
DUP2
MSTORE
PUSH1 0x20
ADD
PUSH1 0x40
MLOAD
DUP1
SWAP2
SUB
SWAP1
RETURN
```

All of this is required to `readNumberOfHorses`. This is quite a bit different to what we saw with Huff:

```js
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
Let's find out what's going on.

```js
JUMPDEST   // [func_selector]
PUSH0      // [0x00, func_selector]
SLOAD      // [numHorses, func_selector]
```

This first bit should be pretty clear! We begin by PUSH0ing and then executing `SLOAD`. `SLOAD`, we recall takes a stack input `key` and returns the data in storage from that location. We have our horse number on top of our stack! What's happening next?

```js
SLOAD        // [numHorses, func_selector]
PUSH1 0x40   // [0x40, numHorses, func_selector]
MLOAD        // [0x80, numHorses, func_selector]    Memory: 0x40:0x80
SWAP1        // [numHorses, 0x80, func_selector]
DUP2         // [0x80, numHorses, 0x80, func_selector]
MSTORE       // [0x80, func_selector]               Memory: 0x40:0x80, 0x80:numHorses
```

We need to remember that we can't return or do anything with data that exists on our stack, or in storage. It needs to be in memory for this. Unlike Huff, Solidity, we recall, utilizes a `free memory pointer` which we configured at the very start of our byte code!

```js
PUSH1 0x80 ✅
PUSH1 0x40 ✅
MSTORE ✅
```
So, what we're doing is using `PUSH1 0x40` to push this pointer location to the top of our stack, and then we execute `MLOAD` to load the data at this location. This is where we have free memory allocated (`0x80`)!

We're then reordering our stack a little bit using `SWAP1` and `DUP2`. This is necessary to pass the correct stack inputs to our final call in this chunk `MSTORE`.

`MSTORE` takes the top item of our stack (the memory offset, or location of free memory that our pointer gave us), and stores there the second from the top item in our stack - numHorses. We now have `0x40:0x80` and `0x80:numHorses` as items at their respective locations in memory!

Our next step would normally be updating our `free memory pointer` with the next location of free memory, but Solidity is actually smart enough to know the call is about to end and memory won't be accessed anymore, so `MLOAD` is never called!

Let's see how the call completes it's return though:

```js
PUSH1 0x20      // [0x20, 0x80, func_selector]
ADD             // [0xa0, func_selector]
PUSH1 0x40      // [0x40, 0xa0, func_selector]
MLOAD           // [0x80, 0xa0, func_selector]
DUP1            // [0x80, 0x80, 0xa0, func_selector]
SWAP2           // [0xa0, 0x80, 0x80, func_selector]
SUB             // [0xa0 - 0x80, 0x80, func_selector]
SWAP1           // [0x80, 0xa0 - 0x80, func_selector]
RETURN          // [func_selector]
```

This seems like a lot but it makes sense when broken down a bit. We first `PUSH1 0x20`, then execute `ADD` this adds the size of the data (32 bytes) to the location of our last recorded free memory (`0x80`).

`PUSH1 0x40` then `MLOAD` are used to access the last recorded offset of free memory again (0x80), and then DUP1 duplicates this. We `SWAP2` and `SUB` as a means to calculate the size of our data being returned `0xa0 - 0x80 = 0x20` or `32 bytes`.

`SWAP1` then positions our desired memory offset, where `numHorses`, was stored to the top of our stack and we call `RETURN`.

`RETURN` takes a memory offset and a size in bytes as stack inputs, so we're returning 32 bytes of data located at `0x80` in memory aka `numHorses`!

#### At last
According to what we have seen, walking through every single opcode in this contract's creation and runtime bytecode. It is noticible that Huff implementation can definitely be more efficient than Solidity because we by pass a few checks (for better or worse) and don't have to manage a `free memory pointer`!

Here's where we've come so far:

<details>
<summary>Opcodes</summary>

```js
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE ✅
    DUP1 ✅
    ISZERO ✅
    PUSH1 0x0e ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    PUSH1 0xa5 ✅
    DUP1 ✅
    PUSH2 0x001b ✅
    PUSH0 ✅
    CODECOPY ✅
    PUSH0 ✅
    RETURN ✅
    INVALID ✅
​
    PUSH1 0x80 ✅
    PUSH1 0x40 ✅
    MSTORE ✅
​
    CALLVALUE ✅
    DUP1 ✅
    ISZERO ✅
    PUSH1 0x0e ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    PUSH1 0x04 ✅
    CALLDATASIZE ✅
    LT ✅
    PUSH1 0x30 ✅
    JUMPI ✅
​
    PUSH0 ✅
    CALLDATALOAD ✅
    PUSH1 0xe0 ✅
    SHR ✅
​
    DUP1 ✅
    PUSH4 0xcdfead2e ✅
    EQ ✅
    PUSH1 0x34 ✅
    JUMPI ✅
​
    DUP1 ✅
    PUSH4 0xe026c017 ✅
    EQ ✅
    PUSH1 0x45 ✅
    JUMPI ✅
​
    JUMPDEST ✅
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    PUSH1 0x43 ✅
    PUSH1 0x3f ✅
    CALLDATASIZE ✅
    PUSH1 0x04 ✅
    PUSH1 0x59 ✅
    JUMP ✅
​
    JUMPDEST ✅
    PUSH0 ✅
    SSTORE ✅
    JUMP ✅
​
    JUMPDEST ✅
    STOP ✅
​
    JUMPDEST ✅
    PUSH0 ✅
    SLOAD ✅
    PUSH1 0x40 ✅
    MLOAD ✅
    SWAP1 ✅
    DUP2 ✅
    MSTORE ✅
    PUSH1 0x20 ✅
    ADD ✅
    PUSH1 0x40 ✅
    MLOAD ✅
    DUP1 ✅
    SWAP2 ✅
    SUB ✅
    SWAP1 ✅
    RETURN ✅
​
    JUMPDEST ✅
    PUSH0 ✅
    PUSH1 0x20 ✅
    DUP3 ✅
    DUP5 ✅
    SUB ✅
    SLT ✅
    ISZERO ✅
    PUSH1 0x68 ✅
    JUMPI ✅
​
    PUSH0 ✅
    DUP1 ✅
    REVERT ✅
​
    JUMPDEST ✅
    POP ✅
    CALLDATALOAD ✅
    SWAP2 ✅
    SWAP1 ✅
    POP ✅
    JUMP ✅
    INVALID ✅
​
    LOG2
    PUSH5 0x6970667358
    INVALID
    SLT
    KECCAK256
    INVALID
    ADD
    INVALID
    PUSH13 0x40d0ed98f16c7769ffde7109d5
    INVALID
    SWAP16
    SWAP14
    INVALID
    INVALID
    BALANCE
    PUSH23 0x9a77032ceb92497a64736f6c63430008140033
```

</detals>

## Metadata

After contract's `creation code` and `runtime code`. All that's left is the `metadata` ...it kinda looks like a mess at the end of our contract's opcodes.

```js
LOG2
PUSH5 0x6970667358
INVALID
SLT
KECCAK256
INVALID
ADD
INVALID
PUSH13 0x40d0ed98f16c7769ffde7109d5
INVALID
SWAP16
SWAP14
INVALID
INVALID
BALANCE
PUSH23 0x9a77032ceb92497a64736f6c63430008140033
```
Ultimately, this is inaccessible code that exists to detail things like compiler version, how the contract was compiled or optimized etc. Tools like etherscan utilize metadata like this for verification purposes for example.

If you'd like to learn more about it. You can go to [Solidity Compiler](https://docs.soliditylang.org/en/latest/metadata.html).

## Decompilers - Disassembly

At this point we could maybe even decompile our contract back into some resemblance of Solidity code by following through the execution!

This isn't something we necessarily have to do ourselves though. There exist tool such as [Dedaub](https://app.dedaub.com/decompile) that can try to decompile byte code for us!

Try entering our contract's runtime code into this tool and see how it does (it may take a few minutes to decompile).

Remember,

```bash
$ forge inspect HorseStore bytecode     <-- to get the contract bytecode
$ forge inspect HorseStore deployedBytecode    <-- to get the runtime bytecode
```

<details>
<summary>Solidity Contract:</summary>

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
</details>

<details>

<summary>Dedaub result:</summary>

```js
uint256 stor_0; // STORAGE[0x0]
​
​
​
function function_selector() public payable {
    revert();
}
​
function 0xcdfead2e(uint256 varg0) public payable {
    require(msg.data.length - 4 >= 32);
    stor_0 = varg0;
}
​
function 0xe026c017() public payable {
    return stor_0;
}
​
// Note: The function selector is not present in the original solidity code.
// However, we display it for the sake of completeness.
​
function function_selector( function_selector) public payable {
    MEM[64] = 128;
    require(!msg.value);
    if (msg.data.length >= 4) {
        if (0xcdfead2e == function_selector >> 224) {
            0xcdfead2e();
        } else if (0xe026c017 == function_selector >> 224) {
            0xe026c017();
        }
    }
    fallback();
}
```

</details>

So it's .. not great, but we can definitely see the flavour of what our Solidity contract was doing. We see the `0xcdfead2e` function taking a uint256, and storing that at storage slot 0 - this is our `setNumberOfHorses` function!

We can also see the `0xe026c017` function returning a value from storage slot 0, this is of course our `readNumberOfHorses` function.

You can also check out [Heimdall-RS](https://github.com/Jon-Becker/heimdall-rs) as another option for decompiling bytecode!

## Recap

This skill is important as, maybe we're dealing with Assembly, or auditing a compiler or super optimizing a contract - this skill set can be very useful when things get low level or difficult.

Mentioning it often, but if you want to familiarize yourself even further with all the different opcodes in the EVM absolutely check out [evm.codes](https://www.evm.codes/#34?fork=cancun). If you don't feel comfortable with opcodes yet, the more you play with them the better you will be.

Most smart contracts are compiled into 3 sections:

1. Contract Creation

2. Runtime

3. Metadata

*Huff generally omits metadata and just compiles into Contract Creation and Runtime code.*

We have seen that in Solidity, all code starts with setting up a free memory pointer

```js
PUSH1 0x80
PUSH1 0x40
MSTORE
```
We didn't update it often in codebase, but we can see that if accessing memory often we would need to consistently keep track of where free memory is located by updating this pointer.

Solidity, at the opcode level, performs a bunch of checks, like checking calldata for msg.value and assuring `calldata` being passed is of the correct size.

**msg.value check**:

```js
CALLVALUE ✅
DUP1 ✅
ISZERO ✅
PUSH1 0x0e ✅
JUMPI ✅
```

**Call data size check**:

```js
JUMPDEST ✅
PUSH1 0x43 ✅
PUSH1 0x3f ✅
CALLDATASIZE ✅
PUSH1 0x04 ✅
PUSH1 0x59 ✅
JUMP ✅
```

Our Contract Creation code is going to contain the CODECOPY opcode which is why executes putting our contract on-chain.

```js
JUMPDEST ✅
POP ✅
PUSH1 0xa5 ✅
DUP1 ✅
PUSH2 0x001b ✅
PUSH0 ✅
CODECOPY ✅
PUSH0 ✅
RETURN ✅
INVALID ✅
```

In Solidity, the `runtime code` was going to be the entry point of our contract for any `calldata` passed to it, and functions similarly to the `MAIN()` macro we wrote in Huff.

Solidity's `function dispatching` works as after all the checks are passed! The dispatcher will compare the first 4 bytes of our received calldata to find a match with the known `function selectors` of our contract and will use any found matches to route our execution to the appropriate `JUMPDEST`

```js
PUSH0 ✅
CALLDATALOAD ✅
PUSH1 0xe0 ✅
SHR ✅
​
DUP1 ✅
PUSH4 0xcdfead2e ✅
EQ ✅
PUSH1 0x34 ✅
JUMPI ✅
​
DUP1 ✅
PUSH4 0xe026c017 ✅
EQ ✅
PUSH1 0x45 ✅
JUMPI ✅
```

There are explanations about reference and manipulate the free memory pointer and saving and loading for storage!  
A detailed walkthrough covering every single opcode and disassembled this entire contract and stepped through what each of these opcodes is doing.

## Precompiles

`Precompiles` are effectively fixed address contracts that come bundled with the EVM and perform certain tasks. They function similarly to opcodes when compiled and are worth keeping an eye out for when decompiling contracts.

If you see a hardcoded address in a contract's opcodes, they may be working with a precompile. Similarly, if you see STATICCALL being used on a weird address like `0x01`, they may as well being interacting with a precompile.

Take a look at precompiles [here on evm.codes](https://www.evm.codes/precompiled) to become more familiar.