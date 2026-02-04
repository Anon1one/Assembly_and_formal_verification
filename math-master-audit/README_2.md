## WAD, RAY, RAD

What exactly is a "WAD"? Originally introduced in dapptools as part of the DS test system, "WAD," along with "RAY" and "RAD," gained popularity through platforms like MakerDAO and Compound. These terms are crucial in understanding fixed-point decimals in digital token systems.  

* **WAD**: Represents a token with 18 decimal places. For instance, "WAD" is used to denote `1E18` or one followed by eighteen zeros, making it a common standard in digital tokens for representing decimals.

* **RAY**: Denotes a higher precision level, specifically `1E27` — 27 decimal places.

* **RAD**: Used for extremely high precision, equating to `1E45` — 45 decimal places.

#### Historical Context and Clarifications

The name "WAD" is not an acronym but is humorously compared to a bundle of paper, banknotes, or documents, similar to a thick stack of index cards—a "WAD" of numbers, so to speak. This comparison emphasizes the compactness and substantial quantity of data or value these terms represent in digital form.

---

### Revisit

#### `mstore(p,v)` function

Use to store data in memory in solidity, particularly important when dealing with assembly level code.  

`p` represents the position in the memory where data is to be stored.  
`v` represents the value to be stored at the specified memory position.  

#### `revert(p,s)` function

Used to halt and revert any changes made by a transaction when conditions are not met, while returning an error message.  

* `p` and `s`: Indicate the offset in memory (in bytes) where the error message starts (`p`) and the size of the error message (`s`).  

The value stored at a position using `mstore` might be referred to by the `revert` function to provide an error message.

* The notation `p...p+32` means that the operation affects the memory from position `p` to `p+32`, essentially covering 32 bytes.  

>**_Remember_** `0x40` memory position is commonly used as the free memory pointer in Solidity.

---

#### Informational
Two good function to calculate sqrt in solidity (or in any language):  
* [From solmate](https://github.com/transmissions11/solmate/blob/89365b880c4f3c786bdd453d4b8e8fe410344a69/src/utils/FixedPointMathLib.sol#L164)

* Based on uniswap:

```solidity
function uniSqrt(uint256 y) internal pure returns (uint256 z) {
        if (y > 3) {
            z = y;
            uint256 x = y / 2 + 1;
            while (x < z) {
                z = x;
                x = (y / x + x) / 2;
            }
        } else if (y != 0) {
            z = 1;
        }
    }
```

> In the `sc-exploits-minimized` by cyfrin updraft you can find examples of Stateless fuzzing, Stateful fuzzing, Handler Fuzzing, Various forms of formal verification.

---

## Introduction to Formal Verification and Symbolic Execution

Formal verification is a powerful concept in software testing, particularly useful for verifying the correctness of functions. It involves using mathematical models to prove or disprove properties of a system. Unlike fuzzers, which apply random inputs to discover bugs, formal verification employs a rigorous mathematical approach to ensure that a system behaves as intended under all possible conditions.

### Understanding Symbolic Execution
Symbolic execution is a technique used in formal verification that involves exploring different paths in a program. Each path is represented mathematically, transforming the code into a set of mathematical expressions. This method helps in auditing by allowing you to understand how different inputs affect the program's behavior.

## Formal Verification tools

### Halmos

#### Setting Up Halmos

Python is required for the utilisation of Halmos.  
So you can use `pip/pipx` to install it:  

```bash
$ pip install halmos
```

Alternatively, for a more isolated setup, consider using Pipx to install Halmos:  

```bash
$ pipx install halmos
```

You can use Halmos just as you do foundry testing, Halmos allows `assert` functionality to do Formal Verfication. for example:  

```solidity
// SPDX-License-Identifier: MIT
pragma solidity 0.8.20;

import {Test} from "forge-std/Test.sol";
import {StdInvariant} from "forge-std/StdInvariant.sol";
import {FormalVerificationCatches} from "../../../src/invariant-break/FormalVerificationCatches.sol";

contract HalmosTest is StdInvariant, Test {
    FormalVerificationCatches fvc;

    function setUp() public {
        fvc = new FormalVerificationCatches();
    }

    // But symbolic execution does catch it!!!
    // halmos --function check_hellFunc_doesnt_revert_halmos
    function check_hellFunc_doesnt_revert_halmos(uint128 num) public view {
        // perform low level call
        (bool success,) = address(fvc).staticcall(abi.encodeWithSelector(fvc.hellFunc.selector, num));
        assert(success);
    }

    // You should see the following output
    //     [FAIL] check_hellFunc_doesnt_revert_halmos(uint128) (paths: 10/18, time: 3.05s, bounds: [])
    // Counterexample:
    //     p_num_uint128 = 0x0000000000000000000000000000000000000000000000000000000000000063 (99)
}
```

You can run the test using Halmos as:

```bash 
$ halmos --function check_hellFunc_doesnt_revert_halmos
```

To get further more you can refer to the Halmos docs [here](https://github.com/a16z/halmos/blob/main/docs/getting-started.md).

### File system in Certora Formal Verification

There are two kinds of file in Certora FV that is `.spec` and `.conf` and sometimes you will also see `harness` folder.

The `.spec` files will contain all the rules and invariants needed for verification.    
The `.conf` files include paramters and settings for the certora prover, specifying the files to be verified and any other necessary flags or commands.    
There is an extension also in vscodium/vscode, Certora Verification Language extension for better syntax highlighting and file formatting.  

#### Defining Rules and Invariants in CVL

1. **Introduction to CVL:**  
    * CVL, or Certora Verification Language, is a domain-specific language used in formal verification, similar to Solidity but with additional features tailored for formal methods.
2. **Specifying Invariants and Rules:**
    * **Rules**: These are sequences of commands simulated during verification to test specific conditions or sequences of actions. They can be described as procedural checks, such as "If X and Y occur, then Z must hold.
    * **Invariants**: These describe a state or property of the system that must always hold true, regardless of the system's state or the actions performed.

**You can follow the examples, how to write `conf` file, `spec` file, rules, invariants in [sc-exploits-minimized](https://github.com/Cyfrin/sc-exploits-minimized/tree/main/test/invariant-break)**

### Setting Up Certora CLI

Steps:

1. Accessing the Required tools:
    * Ensure Python and pip (preferably pip3) are installed since Certora is a Python package.

    * Although `pipx` is recommended for a more isolated installation, `pip3` can also be used based on personal preference.

2. Installing Certora Prover Package:

    * Use the command `pip install certora-cli`.

    * Alternative for a more isolated setup: `pipx install certora-cli`.

3. Configuring the Environment:

    * Export your Certora key as an environment variable using: `export certora_key=<your_key>`.

    * Ensure the environment supports this setup (e.g., WSL, macOS, Linux).

    * Maintain the key by re-exporting it every time the shell is restarted.

4. Utilizing Certora CLI:

    * Confirm the CLI is correctly installed by running commands like `certora run help` or `certora run version` to get detailed outputs and version information.

#### Managing Solidity Versions with solc-select
**Installation and Configuration**

* Install `solc-select` via `pipx` to manage different versions of the Solidity compiler.

* Use commands like `solc-select use 0.8.7` to switch between installed versions as needed.

* If a version is not installed, install it using `solc-select install <version>`.

**Operational Tips**

* Running `solc-select help` provides guidance and confirms the current setup.

* Always ensure the appropriate Solidity version is active for your projects by checking with `solc version`.

## CVL

#### Methods block

It is like declaring a interface for any contract in solidity. This is not strictly necessary since Certora is capable of discerning available functions on its own. However, to clarify our intentions, we explicitly define a methods block.

You will often notice the use of `envfree` keyword, 

**Understanding the `envfree` Keyword**  
According to Certora's documentation, the methods block can contain two types of method or function declarations: nonsumary and summary. Focusing on nonsumary declarations, which mirror interface definitions in Solidity closely.  
This `envfree` tag has two significant implications:  

1. **Simplifying Calls:** When using the Certora verification language, there's no need to explicitly pass an environmental value as the first argument during method calls.

2. **Independence from Environment Variables:** The prover ensures that the method’s implementation in the contract being verified does not depend on any environmental variables. This means aspects like message value, message sender, and the broader environment where the function is called are irrelevant.

#### Handling Reversions

Suppose you have a function `hellFunc` that should not revert under any circumstances. To test this, we use a modified function call:

```js
hellFunc!@withrevert(number);
```
Alongside this function call, we implement an assertion to check that the function does not cause a revert:

```js 
assert(lastReverted == false);
```
Here, `lastReverted` acts as a keyword in Certora, a tool we are using. It updates to reflect whether the last executed Solidity function caused a revert or not.

#### Understanding Storage Invariants with Certora

**Havocing** is a crucial concept in Certora where storage variables may assume any value due to external influences, thus impacting the function's behavior.   

When working with Certora to verify smart contracts, it's crucial to ensure that the storage does not undergo unexpected changes. In scenarios where storage should remain constant, Certora is employed to validate that these conditions are upheld throughout the execution of the contract.

**Setting Preconditions in Certora**  
To effectively use Certora, it's important to set preconditions that mimic the initial state of storage variables, similar to how assumptions are made in Foundry using syntax like `vm.assume(x = y)`. In Certora, we leverage the require keyword to establish these preconditions, ensuring that storage variables maintain their designated values during the verification process.


**Example of Implementing Preconditions**  
To illustrate, consider setting a precondition where a specific storage variable, such as a number in the contract, should equal ten. The syntax for this would be:

```js
require currentContract.number == 10;
```

By specifying these conditions, you are instructing Certora to assume these are the starting values and to verify the contract under the assumption that these values do not change.

#### Rationale Behind Using Preconditions
The need for explicitly defining these preconditions arises particularly when external libraries or calls are involved, which might alter the state of the storage unpredictably. In such cases, without these preconditions, Certora might assume that storage can be modified freely, leading to incorrect verifications.

#### Coming back to `envfree`

Without the `envfree` attribute, any function in Certora, such as `hellFunc`, requires the environment (`env`) to be explicitly passed as the first parameter. This environment encompasses various system and transaction properties like message sender, block number, and message value.

When you attempt to invoke `hellFunc` without specifying the environment, Certora responds with an error indicating the absence of the necessary environment parameter. To rectify this, you need to include `env e` as the first parameter in your function call, as demonstrated:  

```js
env e;
```
Here, `env` is a special type in Certora that represents the transaction's context, necessary for functions that are not environment-independent.

If the function dont expect any `msg.value`, you can put the contraint as:

```js
require(e.msg.value==0);
```

#### Advance parameters in `.conf` file

* `--wait_for_results`

This parameter ensures that the cloud job completes before proceeding, and it displays both the log and the results. Detailed descriptions of these parameters can be found in the documentation.

* `--rule_sanity`

This feature is accessible from the Command Line Interface (CLI). By enabling sanity checking for rules, we can filter out ineffective or incorrect rules. For example, if you input a rule such as `rule high` followed by `assert true`, the system, like a hypothetical `certora approver`, would recognize this as a tautology — a rule that is always true — and discard it as invalid.

* `--optimistic_loop`

This setting is particularly useful for managing loops, such as for-loops or while-loops, in your code. It assists in unrolling loops under certain conditions, labeled as `loop unwind condition`. This can be especially beneficial when dealing with large loops that are unlikely to cause issues, effectively simplifying the loop handling by assuming that the unrolling will not lead to errors.

#### Setting Up Certora for Formal Verification

It is better to create a dedicated `certora` folder, where you can put all your `.conf` and `.spec` and `harnesses`.   
We know Certora uses its own Certora Verification Language (CVL), much of the foundational work can be adapted from existing Solidity code.

**Dealing with Internal Functions**  
A significant challenge arises when dealing with internal functions, which cannot be directly verified. To circumvent this, we can introduce a "harness contract." This contract acts as a wrapper around the libraries/contracts, exposing internal functions as external ones that Certora can interact with for verification purposes.  

#### Understanding Harnesses in Formal Verification
Harnesses play a crucial role in the formal verification of code, particularly when employing tools like the Certora Prover. Here comes the concept of sound versus unsound verifications:

* **Sound Verification**: In this scenario, if there are any rule violations in the code being verified, they are guaranteed to be reported by the Certora Prover. This ensures a comprehensive check where no real bugs are overlooked.

* **Unsound Verification**: This involves approximations that might cause real bugs to be missed. Certain techniques like loop unrolling or specific types of harnessing can lead to unsound verification, where not all potential errors are caught.

#### Implications of Harnessing on Code Verification
When wrapping a library in an external contract, it introduces complexities in verification:

* **Effect on Prover's Reasoning**: The prover may struggle to ascertain that the harness does not influence the return values, potentially leading to overlooked issues.

* **Solidity Specifics**: Certain peculiarities in Solidity might cause unexpected behavior when a library function is wrapped by an external function. This could lead to anomalies that are hard to predict and detect in verification processes.

* **Verification of Wrapped Functions**: Even though it's technically considered unsound when a function is wrapped in a harness, it's still validly verified within the context of that harness. This means, while it may not meet the strictest criteria for sound verification, it still undergoes formal verification to ensure reliability as much as possible.

### There is a lot of similarities between solidity and CVL but things differ

1. CVL Definitions for Constants

    Consider a scenario where you're working with a common expression, like 1E18, in your Solidity code. Instead of repeating this value throughout your code, you can define it once using CVL and reference it wherever needed. Here's how you can do it:


    * **Identify the Common Value**: In our example, `1e18` is a frequently used number that represents a significant value in Ethereum, typically used to convert Ether to Wei.

    * **Create a CVL Definition**:
 
    **Definition**: To correct this, define it like so:
    ```js
     definition WAD() returns uint256 = 1000000000000000000;
    ```
    Add parentheses to ensure the expression is evaluated correctly.

    * **Replace the Hard-Coded Values**: Replace all instances of `1e18` in your code with the new CVL definition. For instance, use `WAD` instead of `1e18`.

2.  The term `type(uint256).max` is not something that actually exists in Certora’s context so we need to change it as follows:

```js
max_uint256 
```
3.  The variable `max_uint256` has a type of `mathint` and not `uint256`, because it cannot underflow nor overflow.
To solve this, you can assert like:

```js
assert_uint256(max_uint256 / x));
```
This will assert the division is always a `uint256`.

#### Invariants in Certora

This involves ensuring a consistent condition across the smart contract, such as ensuring a function always returns a specific value.  
You can transform a rule into an invariant by simply using the `invariant` keyword.  

**Example of an Invariant**:
```js
invariant check_testMulWadUp()
    tue == true;
```
This format includes:

* The `invariant` keyword.

* A function-like naming for the invariant.

* Input parameters (if any).

* A boolean expression stating the invariant condition.

* Optional prechecks or preserved blocks following the boolean expression.

#### Differences Between Rules and Invariants
While both rules and invariants aim to ensure conditions within smart contracts, they are used slightly differently:

* **Rules** are generally more complex and may involve multiple conditions or steps.

* **Invariants** are best suited for conditions that can be expressed as a single boolean statement, enhancing readability and ease of understanding.

#### Rewriting Tests as Invariants

```js
invariant mulWadUpInvariant(uint256 x, uint256 y)
```

**Defining the Invariant**  
Our invariant is straightforward:

```js
mulWadUP(x,y) == assert_uint256(x + y == 0 ? 0 : (x * y - 1) / WAD() + 1);
```

#### Handling Preconditions with Preserved Blocks
It's crucial to recognize that the validity of our invariant depends on certain preconditions. In Certora, we manage this through what is known as a preserved block. Here’s how we set it up:

```js
{
    preserved {
            require(x == 0 || y == 0 || y <= assert_uint256(max_uint256 / x));
        }
}
```

Inside the preserved block, we specify the preconditions that need to be true for the invariant to hold reliably. This approach helps in clearly delineating the dependencies of our invariant.

---

Now let's compare the `sqrt` function with some assumed function like uniswap square root and solmate sqrt that they are correct:  

#### Formal Verification: The Naive Approach

When approaching formal verification, it’s essential to start by employing a naive method before exploring more sophisticated tools. The first step typically involves basic fuzz testing to determine the robustness of the function under scrutiny.  

#### Exploring the Basics with Halmos

The Halmos function is used to illustrate the initial verification steps. Upon pasting the function into the verification tool, we may encounter several 'Unknown' results, indicating that the paths have not been fully explored. This is primarily due to a loop unrolling bound of two.

#### Understanding Loop Unrolling Bound

The core of the issue lies in the function's while loop (here, uniswap's sqrt function, uniSqrt). When the variable `y` is significantly large, the loop executes numerous iterations. The loop unrolling bound, set to a default of two, restricts the depth of exploration, which in turn hampers the tool’s ability to fully analyze the function. To mitigate this, the loop unrolling bound is increased drastically (e.g., to 1000) to enhance the thoroughness of the test.

#### Encountering the Path Explosion Problem

When you re-running the test with an increased loop unrolling bound, it becomes evident that this approach is impractical for extensive loops. The function execution becomes exceedingly long, potentially infinite, highlighting a significant issue known as the `path explosion problem`. This occurs when the function contains an overwhelming number of possible execution paths or symbolic variables, making it computationally challenging to explore all paths fully.

Now here comes the certora, becuase the configuration with halmos can be restrictive, certora allows wide range of configuration, one can leverage.  
Therefore doing the same test with certora is advantageous because of custom configurations. 

#### Review and Correction of Loop Handling

**Problem Identification**:  
The optimistic loop setting, while useful under certain conditions, is identified as inappropriate for this case. It simplifies loop handling at the cost of thoroughness, leading to potentially misleading verification outcomes.

**Solution Implementation**:  
To address this, the optimistic loop parameter is removed from the configuration to ensure a more accurate and reliable verification process. The system is rerun to observe outcomes under these new settings.

#### Addressing Verification Timeouts

**Managing Timeouts:**    
Persistent timeout issues indicate a deeper problem related to the complexity of the paths involved in the verification, known as the path explosion problem. This issue, where the number of verification paths grows exponentially with the code complexity, challenges the tool's capacity to verify within reasonable time limits.  

**Documentation Consultation:**  
Further guidance is sought from the `Certora` documentation, which provides strategies for managing timeouts, such as adjusting loop iteration settings and extending timeout limits. However, these adjustments might still not suffice due to the inherent complexity of the code paths, emphasizing the limitations of current verification technologies in handling complex scenarios.

#### Modular Verification of the Square Root Function
**Introduction to Modular Verification**    
To tackle the complexity of verifying a square root function, we utilize a strategy known as modular verification. This method involves dividing a complex problem into simpler, manageable subproblems—a process called modularization.

lets take an example from this repo only:  

The solmate square root function, reveals an interesting aspect when compared side-by-side with the Uniswap version. Upon cleaning up the code for better readability, it's evident that while the first halves of these functions differ, their second halves are identical—both perform similar operations like right shifts, additions, and divisions.

**Hypothesis for Simplification**  

The identical lower halves of these functions suggest that if the solmate square root is accurate, then the top halves should, theoretically, produce the same results. This assumption allows us to hypothesize that difficulties in full verification might stem from the complex operations in the lower half, potentially leading to path explosion issues. Simplifying the verification to just the upper halves might offer a more manageable solution.   

So, we can just test the top halves of both the function's (solmate sqrt's top half and mathMasters' top half).

You may also try out the fuzzing on these   halves now.  

Comming back to certora...  

Running this `invariant/rule` with certora will reveal the case where this invariant breaks.  

Now you you the top half of the MathMasters is actually wrong, but it is difficult to figure out, why? --> for this you can try to convert all the dec values used in MathMasters sqrt function and you will find the inconsistency that there is 'FFF2A' instead of 'FFFFF' replacing this 'FFF2A' with 'FFFFF' will solve the problem.

