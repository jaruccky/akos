hexdump [-c]
objdump [-t] [-d]
nm [-C]

objcopy −−strip-debug libawesome.so libawesome_stripped.so
objcopy -O binary --only-section=.text app app_text.bin