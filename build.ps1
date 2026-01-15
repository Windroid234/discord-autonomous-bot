# 1. Force CMake to use GCC/G++ (Crucial to prevent Clang hijacking)
$env:CC="gcc"
$env:CXX="g++"

# 2. Configure with the MinGW Triplet
# Note: specific triplet flags are added below
cmake -B build -S . -G "Ninja" `
    -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" `
    -DVCPKG_TARGET_TRIPLET=x64-mingw-static `
    -DVCPKG_HOST_TRIPLET=x64-mingw-dynamic

# 3. Build the project
cmake --build build