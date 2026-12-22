python3 tools/learnset_helpers/make_tutors.py tools/learnset_helpers/build/all_tutors.json
Memory region         Used Size  Region Size  %age Used
           EWRAM:      227620 B       256 KB     86.83%
           IWRAM:       28392 B        32 KB     86.65%
             ROM:    26957108 B        32 MB     80.34%
cd build/emerald && arm-none-eabi-ld -Map ../../pokeemerald.map --print-memory-usage --gc-sections -T ../../ld_script_modern.ld -o ../../pokeemerald.elf <objs> <libs> | cat
tools/gbafix/gbafix pokeemerald.elf -t"POKEMON EMER" -cBPEE -m01 -r0 --silent
arm-none-eabi-objcopy -O binary pokeemerald.elf pokeemerald.gba
tools/gbafix/gbafix pokeemerald.gba -p --silent
EXIT=0