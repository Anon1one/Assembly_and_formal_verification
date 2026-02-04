/*
 * Verification of GasBadNftMarketplace
*/

using GasBadNftMarketplace as gasBadNftMarketplace;
using NftMarketplace as nftMarketplace;

// without the `_.` thing, it just equivalent to saying currentContract.getListing or currentContract.getProceeds
methods {
    function getListing(address nftAddress, uint256 tokenId) external returns (INftMarketplace.Listing) envfree;
    function getProceeds(address seller) external returns (uint256) envfree;
    function _.safeTransferFrom(address, address, uint256) external => DISPATCHER(true); // this DISPATCHER(true) will tell certora to conisder only the contracts in .conf file to consider the safeTransfer from and do not arbitarily consider any other contract that may be called by the functions in the contract listed in conf file
    function _.onERC721Received(address, address, uint256, bytes) external => DISPATCHER(true);
}

// persistent ghost mathint listingUpdatesCount {
//     init_state axiom listingUpdatesCount == 0; // through this we are telling certora to always initialise the variable as 0 OR we can say->
//     // intial state wiil be 0 and require (axiom works like require here) such to be true
// }

// // the keyword axiom is not enough to keep the ghost varaible zero, because if certora do not know whether any function can effect the variable, it is going to havoc it
// // therefore the keyword persistent is required
// persistent ghost mathint log4count {
//     init_state axiom log4count == 0;
// }

ghost mathint listingUpdatesCount {
    init_state axiom listingUpdatesCount == 0;
}

ghost mathint log4count {
    init_state axiom log4count == 0;
}

// this hook is saying whenever there is sstore(storage is written) on s_listings (and price is updated), listingUpdatesCount++
hook Sstore s_listings[KEY address nftAddress][KEY uint256 tokenId].price uint256 price {
    listingUpdatesCount = listingUpdatesCount + 1;
}

// this hook is saying whenever there is log4 opcode trigger -> log4count++
hook LOG4(uint offset, uint length, bytes32 t1, bytes32 t2, bytes32 t3, bytes32 t4) {
    log4count = log4count + 1;
}

invariant anytime_mapping_update_event_emitted()
    listingUpdatesCount <= log4count;

// parametric rule as it contains undefined variable `method`
rule calling_any_function_should_result_in_each_contract_having_the_same_state(method f, method f2) {
    // by this rule we are going to call the same function on GasBadNftMarketplace and NftMarketplace
    // compare the getter functions of both to conclude they are the same
    require(f.selector == f2.selector);
    env e;
    calldataarg args;
    address lsitingAddr;
    uint256 tokenId;
    address seller;

    require(gasBadNftMarketplace.getProceeds(e, seller) == nftMarketplace.getProceeds(e, seller));
    require(gasBadNftMarketplace.getListing(e, lsitingAddr, tokenId).price == nftMarketplace.getListing(e, lsitingAddr, tokenId).price);
    require(gasBadNftMarketplace.getListing(e, lsitingAddr, tokenId).seller == nftMarketplace.getListing(e, lsitingAddr, tokenId).seller);

    gasBadNftMarketplace.f(e, args);
    nftMarketplace.f2(e, args);

    assert(gasBadNftMarketplace.getProceeds(e, seller) == nftMarketplace.getProceeds(e, seller));
    assert(gasBadNftMarketplace.getListing(e, lsitingAddr, tokenId).price == nftMarketplace.getListing(e, lsitingAddr, tokenId).price);
    assert(gasBadNftMarketplace.getListing(e, lsitingAddr, tokenId).seller == nftMarketplace.getListing(e, lsitingAddr, tokenId).seller);
}
