# weaksbls

SAT-based local search for ASP programs with weak constraints.

## Requirements

- conda
- a C++20 compiler (g++ or clang++)

## Installation

```bash
git clone --recurse-submodules <repository-url>
cd weaksbls
conda env create --file environment.yml
conda activate weaksbls-env
source ./install.sh
```

`install.sh` builds the release binary in `src/weaksatbasedls_c/cpp/bin/weaksbls` and adds it to `PATH`.
If the repository was cloned without `--recurse-submodules`, run `git submodule update --init` first.

## Usage

```bash
weaksbls --alg=<ALGORITHM> [OPTIONS] encoding.asp instance.asp
```

Algorithms: `mb` (MrBeaver, unweighted programs), `wmb` (Weighted MrBeaver), `omb-c`.
All options and their defaults: `weaksbls -h`.

## Publications

Each publication has a release: check out its tag to use the code of the paper.
Its configurations are in `configurations/<publication>/` (`params`, and `solver_args` as a command line).

| publication | tag | configurations |
|---|---|---|
| AAAI-27 | `v1.0` | `configurations/aaai27/` |

### AAAI-27

Configurations tuned with Optuna:

| file | algorithm | polarity heuristic |
|---|---|---|
| `mb_pol0.json` | mb | pol0 |
| `mb_torc.json` | mb | torc |
| `wmb_pol0.json` | wmb | pol0 |
| `wmb_torc.json` | wmb | torc |
| `omb_pol0.json` | omb-c | pol0 |
| `omb_torc.json` | omb-c | torc |

Example:

```bash
git checkout v1.0
weaksbls --alg=wmb --conflict-threshold=2000 --it-num=1900 --p-unsat-obv=0.8 --p-unknown-obv=0.85 --pol-obv=0.95 --polarity-heuristic=pol0 --shift=noshift --tolerance-p-unsat=100 --tolerance-p-unknown=0 encoding.asp instance.asp
```

## License

See `LICENCE`.
