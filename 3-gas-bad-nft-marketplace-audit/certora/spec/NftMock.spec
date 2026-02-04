/*
 * Verification of NftMock
*/

using NftMock as nft;

methods {
    function totalSupply() external returns (uint256) envfree;
    function mint() external;
    function balanceOf(address) external returns (uint256) envfree;
}

invariant totalSupplyIsNotNegative()
    totalSupply() >= 0;

rule miniting_mints_one_nft() {
    env e;
    address minter;

    require(e.msg.value == 0);
    require(e.msg.sender == minter); // if we dont do these require, certora can `havoc` it

    mathint balanceBefore = nft.balanceOf(minter);

    // currentContract is the keyword in certora
    currentContract.mint(e); // when you work with non envfree function , the first argument you pass to it is e 

    assert(to_mathint(nft.balanceOf(minter)) == balanceBefore + 1, "Only one Nft should be minted");
}

/**
 * This is called `parametric` rule
 * This is very similar to stateful fuzzing
 * this rule uses `method` type, which represents any arbitary method
 * and calldataarg type which represents an arbitary set of arguments
 * and by this rule we are trying to say not matter what state changes occur, no matter what functions call certora make,
 * total suppply will not change
*/
// Passing a variable as an input parameter is almost identical to defining it within the rule body.
rule no_change_to_total_supply(method f) {
    env e;
    uint256 totalSupplyBefore = totalSupply();

    calldataarg arg;

    f(e, arg);

    assert totalSupply() == totalSupplyBefore, "Total Supply should not change";
}
