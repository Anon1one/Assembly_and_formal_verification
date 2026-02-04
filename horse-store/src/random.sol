// SPDX-License-Identifier: UNLICENSED
pragma solidity ^0.8.0;

contract Calculator {
    function addition(uint256 numberOne, uint256 numberTwo) public pure returns (uint256) {
        return numberOne + numberTwo;
    }

    function subtraction(uint256 numberOne, uint256 numberTwo) public pure returns (uint256) {
        return numberOne - numberTwo;
    }

    function multiplication(uint256 numberOne, uint256 numberTwo) public pure returns (uint256) {
        return numberOne * numberTwo;
    }

    function division(uint256 numberOne, uint256 numberTwo) public pure returns (uint256) {
        require(numberTwo > 0, "The second parameter should be greater than 0");
        return numberOne / numberTwo;
    }
}
