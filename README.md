# Cache Simulator
Configurable CPU cache simulator for educational and experimental purposes.

## Features
- Fully associative, set-associative, and direct-mapped cache modes (configurable and identifiable via parameters)
- Write-allocate policy (all accesses bring data into cache on miss)
- FIFO & LRU replacement policies
- Hit, miss, and eviction tracking
- Compatible with .txt trace files containing hexadecimal addresses

## Build
To build with g++:
```sh
g++ main.cpp src/caches/cache.cpp src/caches/lru_cache.cpp src/caches/fifo_cache.cpp -o main.exe
```

## Usage
```sh
./main.exe --ways <ways> --set-bits <set-bits> --offset-bits <offset-bits> --replacement-policy <lru|fifo> --trace-file <path/to/file.txt>
```
### Parameters
- `--ways <ways>`: number of ways per set
- `--set-bits <set-bits>`: number of set index bits (number of sets = 2^set-bits)
- `--offset-bits <offset-bits>`: number of block offset bits
- `--replacement-policy <lru|fifo>`: replacement policy (least-recently-used or first-in-first-out)
- `--trace-file <path/to/file.txt>`: path to trace file

## Trace File Format
- .txt file
- One 64-bit hexadecimal address per line
### Example Trace File
```
0x0000000000001000
0x0000000000001010
0x0000000000002000
0x0000000000002010
0x0000000000001000
0x0000000000003000
0x0000000000002000
```


## Example Output
```console
Cache type: set-associative cache
Ways: 2
Set bits: 1
Offset bits: 4
Replacement policy: lru
Trace file: ./tests/test2.txt

Cache simulator successful
Hits: 1
Misses: 6
Evictions: 2
```

## License
MIT License

## Author
Liam Ta (liamta456)
