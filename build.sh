#!/usr/bin/env bash

set -euo pipefail

compiler="clang"
compile_flags="-Wall -std=c99 -Iinclude"
src_files="./src/*.c"
target="bin"
conf="release"
tests="false"
clean="false"
arch="arm64" # TODO: not wired in


clean()
{
	cd "./$target"
	rm -f *.o *.obj *.a *.lib
	cd - > /dev/null
}

usage()
{
    echo Build Gokay from the command line. Requires the appropriate version of clang/gcc to be installed.
    echo
    echo  Available flags:
    echo   -h Display this help message
    echo   -d Set the configuration to Debug
    echo   -z Compile tests
    echo   -t Target
    echo   -c Clean previous build artifacts 
    exit 127
}

while getopts "hdzt:c" opt; do
    case "$opt" in
        h)
            usage
            ;;
        c)
            clean="true"
            ;;
        z)
            tests="true"
            ;;
        d)
            conf="debug"
            ;;
        t)
            target=$OPTARG
            ;;
        \?)
            echo "invalid option: -$OPTARG" >&2
            exit 1
            ;;
        *)
            echo "invalid argument"
            exit 1
            ;;
    esac
done


if [[ $clean == "true" ]]; then
    clean
fi

# check release mode
if [[ $conf == "debug" ]]; then
    compile_args+=(" -O0 -g")
elif [[ $conf == "release" ]]; then
    compile_args+=(" -O3")
fi

$compiler $compile_flags -o "./$target/gokay" $src_files
