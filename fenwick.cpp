#include <cassert>

template <typename T>
struct Fenwick{
    int N;
    vector<T> bit;
    Fenwick(int n){
        assert(n >= 0);
        N = n; bit.resize(N + 1);
    }
    void upd(int v, T val){
        assert(v >= 1 && v <= N);
        for(; v <= N; v += (v & -v)){
            bit[v] += val; 
        }
    }
    T qry(int v){
        assert(v >= 0 && v <= N);
        T res = 0;
        for(; v; v -= (v & -v)){
            res += bit[v];
        }
        return res; 
    }
};
