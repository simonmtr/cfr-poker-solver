cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug   # once
cmake --build build                            # after every change
./build/rps
