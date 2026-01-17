
g++ -E test.cpp -o test_prep.cpp - preprocessing 
g++ -S test.cpp -o test.s - компиляция
g++ -c test.s -o test.o ассемблирование
линковка - с помощью ld

Чтобы увидеть все этапы сборки нужно использовать флаг – g++ -v test.cpp

ld -o test test.o -lc /lib/x86_64-linux-gnu/libstdc++.so.6 -dynamic-linker \
/lib64/ld-linux-x86-64.so.2 /lib/x86_64-linux-gnu/libm.so.6 \
/lib/x86_64-linux-gnu/libgcc_s.so.1 -e main \

ldd - посмотреть прилинкованные библиотеки

дизассемблирование:

hexdump -C hello.o         # HEX-дамп
objdump -D hello.o         # Дизассемблирование

objdump -t hello.o         # Таблица символов
readelf -S hello.o         # Секции ELF