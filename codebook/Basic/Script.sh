cpp hash.cpp -dD -P -fpreprocessed | tr -d "[:space:]" | md5sum | cut -c -6
setarch $(uname -m) -R ./a.out # ASan DEADLYSIGNAL
