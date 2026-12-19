Для запуска бенчмарка:
```
cd solution
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel && PARLAY_NUM_THREADS=4 ./build/bench
```

Лог тестов с моего ноута (впечатляет):
```
OK
```

Лог бенчмарка с моего ноута:
```
generating
sorting
comparing
seq seed 0: 7239
generating
sorting
comparing
par seed 0: 1968
generating
sorting
sort seed 0: 2253
generating
sorting
comparing
seq seed 228: 7363
generating
sorting
comparing
par seed 228: 1904
generating
sorting
sort seed 228: 2155
generating
sorting
comparing
seq seed 666: 7310
generating
sorting
comparing
par seed 666: 1903
generating
sorting
sort seed 666: 2089
generating
sorting
comparing
seq seed 1337: 8012
generating
sorting
comparing
par seed 1337: 1907
generating
sorting
sort seed 1337: 2083
generating
sorting
comparing
seq seed 567889: 7290
generating
sorting
comparing
par seed 567889: 1856
generating
sorting
sort seed 567889: 2109
avg seq: 7442.800
avg par: 1907.600
avg sort: 2137.800
```
