// Binary exponentiation (shared skeleton for binpow / modpow).
template<typename T, typename Mul>
T binexp(T base, long long exp, T res, Mul mul){
	while(exp){
		if(exp & 1) res = mul(res, base);
		base = mul(base, base);
		exp >>= 1;
	}
	return res;
}

long long binpow(long long a, long long b){
	return binexp<long long>(a, b, 1, [](long long x, long long y){ return x * y; });
}

long long modpow(long long a, long long b, long long md){
	return binexp<long long>(a % md, b, 1 % md, [md](long long x, long long y){ return x * y % md; });
}
