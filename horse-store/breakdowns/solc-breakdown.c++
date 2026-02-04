// 1. contract creation code
// free memory pointer
PUSH1 0x80    // [0x80]
PUSH1 0x40    // [0x40]
MSTORE        // []             Memory 0x40 --> 0x80 

// this chuk of of code is checking if any value is sent, then revert, if not jump to 0x000f
// so the thing like         horseStore = new HorseStore{value:2312}(); is not permitted
CALLVALUE     // [msg.value]
DUP1          // [msg.value, msg.value]
ISZERO        // [msg.value==0,msg.value]
PUSH2 0x000f  // [0x000f, msg.value==0, msg.value]
JUMPI         // [msg.value]
PUSH0         // [0x00, msg.value]
DUP1          // [0x00, 0x00, msg.value]
REVERT        // [msg.value]

// jump dest if msg.value==0
JUMPDEST      // [msg.value]
POP           // []
PUSH2 0x0143  // [0x0143]
DUP1          // [0x0143, 0x0143]
PUSH2 0x001d  // [0x001d, 0x0143, 0x0143]
PUSH0         // [0x00, 0x001d, 0x0143, 0x0143]
CODECOPY      // [0x0143]
PUSH0         // [0x00, 0x0143]
RETURN        // [0x00, 0x0143] 
INVALID       // end of contract bytecode creation

// 2. Runtime code 
// Entry point of all calls 
PUSH1 0x80
PUSH1 0x40
MSTORE

// same chunk checking for msg.value
CALLVALUE     // [msg.value]
DUP1          // [msg.value, msg.value]
ISZERO        // [msg.value==0,msg.value]
PUSH2 0x000f  // [0x000f, msg.value==0, msg.value]
JUMPI         // [msg.value]
PUSH0         // [0x00, msg.value]
DUP1          // [0x00, 0x00, msg.value]
REVERT        // [msg.value]

// if msg.value==0, start here!
// continue!

// this block check if calldata size is less 4 bytes then jump to offset 0x0034
JUMPDEST      // [msg.value]
POP           // []
PUSH1 0x04    // [0x04]
CALLDATASIZE  // [calldata_size, 0x04]
LT            // [calldata_size < 0x04]
PUSH2 0x0034  // [0x0034, calldata_size < 0x04]
JUMPI         // []// continue!

// this block check if calldata size is less 4 bytes then jump to offset 0x0034
JUMPDEST      // [msg.value]
POP           // []
PUSH1 0x04    // [0x04]
CALLDATASIZE  // [calldata_size, 0x04]
LT            // [calldata_size < 0x04]
PUSH2 0x0034  // [0x0034, calldata_size < 0x04]
JUMPI         // []

// function dispactcher
PUSH0         // [0x00]
CALLDATALOAD  // [32bytes of calldata]
PUSH1 0xe0    // [0xe0, 32bbytes of calldata]
SHR           // [calldata[0:4]] // reading the function selector from calldata

// dispatching for updateHorseNumber(uint256)
DUP1          // [func_selector, func_selector]
PUSH4 0xcdfead2e   // [0xcdfead2e, func_selector, func_selector]
EQ            // [func_selector==0xcdfead2e]
PUSH2 0x0038  // [0x0038, func_selector==0xcdfead2e]
JUMPI         // []

// dispactching for readNumberOfHorses()
DUP1          // [func_selector, func_selector]
PUSH4 0xe026c017  // [0xe026c017, func_selector, func_selector]
EQ            // [func_selector==0xe026c017]
PUSH2 0x0054  // [0x0038, func_selector==0xe026c017]
JUMPI         // []
 
JUMPDEST  // <-- offset 0x0034
PUSH0
DUP1
REVERT

JUMPDEST     // [func_selector]
PUSH2 0x0052 // [0x0052, func_selector]
PUSH1 0x04   // [0x04, 0x0052, func_selector]
DUP1         // [0x0052, func_selector, 0x0052, func_selector]

// function dispactcher
PUSH0         // [0x00]
CALLDATALOAD  // [32bytes of calldata]
PUSH1 0xe0    // [0xe0, 32bbytes of calldata]
SHR           // [calldata[0:4]] // reading the function selector from calldata

// dispatching for updateHorseNumber(uint256)
DUP1          // [func_selector, func_selector]
PUSH4 0xcdfead2e   // [0xcdfead2e, func_selector, func_selector]
EQ            // [func_selector==0xcdfead2e]
PUSH2 0x0038  // [0x0038, func_selector==0xcdfead2e]
JUMPI         // []

// dispactching for readNumberOfHorses()
DUP1          // [func_selector, func_selector]
PUSH4 0xe026c017  // [0xe026c017, func_selector, func_selector]
EQ            // [func_selector==0xe026c017]
PUSH2 0x0054  // [0x0038, func_selector==0xe026c017]
JUMPI         // []
 
JUMPDEST  // <-- offset 0x0034
PUSH0
DUP1
REVERT

JUMPDEST     // [func_selector]
PUSH2 0x0052 // [0x0052, func_selector]
PUSH1 0x04   // [0x04, 0x0052, func_selector]
DUP1         // [0x0052, func_selector, 0x0052, func_selector]
CALLDATASIZE // [calldata_size, 0x0052, func_selector, 0x0052, func_selector]
SUB          
DUP2
ADD
SWAP1
PUSH2 0x004d
SWAP2
SWAP1
PUSH2 0x00ba
JUMP
JUMPDEST
PUSH2 0x0072
JUMP
JUMPDEST
STOP
JUMPDEST
PUSH2 0x005c
PUSH2 0x007b
JUMP
JUMPDEST
PUSH1 0x40
MLOAD
PUSH2 0x0069
SWAP2
SWAP1
PUSH2 0x00f4
JUMP
JUMPDEST
PUSH1 0x40
MLOAD
DUP1
SWAP2
SUB
SWAP1
RETURN
JUMPDEST
DUP1
PUSH0
DUP2
SWAP1
SSTORE
POP
POP
JUMP
JUMPDEST
PUSH0
DUP1
SLOAD
SWAP1
POP
SWAP1
JUMP
JUMPDEST
PUSH0
DUP1
REVERT
JUMPDEST
PUSH0
DUP2
SWAP1
POP
SWAP2
SWAP1
POP
JUMP
JUMPDEST
PUSH2 0x0099
DUP2
PUSH2 0x0087
JUMP
JUMPDEST
DUP2
EQ
PUSH2 0x00a3
JUMPI
PUSH0
DUP1
REVERT
JUMPDEST
POP
JUMP
JUMPDEST
PUSH0
DUP2
CALLDATALOAD
SWAP1
POP
PUSH2 0x00b4
DUP2
PUSH2 0x0090
JUMP
JUMPDEST
SWAP3
SWAP2
POP
POP
JUMP
JUMPDEST
PUSH0
PUSH1 0x20
DUP3
DUP5
SUB
SLT
ISZERO
PUSH2 0x00cf
JUMPI
PUSH2 0x00ce
PUSH2 0x0083
JUMP
JUMPDEST
JUMPDEST
PUSH0
PUSH2 0x00dc
DUP5
DUP3
DUP6
ADD
PUSH2 0x00a6
JUMP
JUMPDEST
SWAP2
POP
POP
SWAP3
SWAP2
POP
POP
JUMP
JUMPDEST
PUSH2 0x00ee
DUP2
PUSH2 0x0087
JUMP
JUMPDEST
DUP3
MSTORE
POP
POP
JUMP
JUMPDEST
PUSH0
PUSH1 0x20
DUP3
ADD
SWAP1
POP
PUSH2 0x0107
PUSH0
DUP4
ADD
DUP5
PUSH2 0x00e5
JUMP
JUMPDEST
SWAP3
SWAP2
POP
POP
JUMP

// 3. Metadata
INVALID
LOG2
PUSH5 0x6970667358
INVALID
SLT
KECCAK256
LOG2
SLOAD
PUSH8 0xe62b25dd220d2a0f
MSTORE8
INVALID
PUSH17 0xaf9c6f233189d41dd55ae3a52eca327286
INVALID
PUSH5 0x736f6c6343
STOP
ADDMOD
EQ
STOP
CALLER

