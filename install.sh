CPP_FOLDER=$(realpath src/weaksatbasedls_c/cpp/)
make -C $CPP_FOLDER cleanRelease
make -C $CPP_FOLDER release -j
if [[ ":$PATH:" != *"$CPP_FOLDER"* ]]; then
    echo "Installing in $CPP_FOLDER";
    export PATH="$CPP_FOLDER/bin:$PATH";
fi