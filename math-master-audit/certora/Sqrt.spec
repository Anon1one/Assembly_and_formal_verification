methods {
    function sqrt(uint256) external returns (uint256) envfree;
    function uniSqrt(uint256) external returns (uint256) envfree;
}

invariant uniSqrtEqualsqrt(uint256 x)
    sqrt(x) == uniSqrt(x);

invariant solmateTopHalfEqualmathMasterTopHalf(uint256 x)
    mathMasterTopHalf(x) == solmateTopHalf(x);