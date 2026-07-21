# Tests

Unit tests for the competitive-programming snippets in this repo. They use a
tiny dependency-free framework (`test_framework.h`) so each snippet can be
compiled and exercised with a plain `g++`.

## Running

```sh
cd tests
make test        # build & run every suite
make clean       # remove build artifacts
```

Requires `g++` with C++17.

## Coverage analysis

Before this suite there were **no tests**, so every module sat at 0% coverage.
Tests were added for the standalone algorithmic modules, prioritizing the ones
that carry real logic. Line coverage (measured with `gcov`, `-O0 --coverage`)
after adding the suites:

| Module        | Tested | Line coverage | Notes                                   |
|---------------|:------:|:-------------:|-----------------------------------------|
| `DSU.cpp`     |  yes   |     100%      | find / union-by-size / component size   |
| `fenwick.cpp` |  yes   |     100%      | point update + prefix query, `int`/`ll` |
| `binpow.cpp`  |  yes   |     100%      | incl. negative bases, reference check   |
| `modpow.cpp`  |  yes   |     100%      | incl. Fermat, reference check           |
| `pbds.cpp`    |  no    |      n/a      | type alias only; needs `__gnu_pbds`     |
| `template.cpp`|  no    |      n/a      | scaffold with empty `solve()`; no logic |

`pbds.cpp` and `template.cpp` contain no testable logic (a type alias and an
empty solve scaffold), so they are intentionally left uncovered.
