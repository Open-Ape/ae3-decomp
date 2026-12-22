Place for local tools, such as a checkout of m2c in `toolchain/m2c`, where `tools/m2c_batch.py` looks for it. Git
ignores everything in this folder except this file. The compilers do not go here: `tools/build.sh` looks for them in
`~/ee-toolchains/` ([docs/build/building.md](../docs/build/building.md)).
