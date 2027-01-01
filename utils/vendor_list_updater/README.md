`python3 update_manuf.py -o oui.h -s`  

This Python script updates the manufacturer list oui.h in deauther2.0/esp8266_deauther.  

`-s` alone keeps only the 1000 vendors with the most OUIs. `-s N` or `--small=N` keeps another number of vendors, where `N` is a positive integer. Only the MAC prefixes of the kept vendors are written.  

Without `-s` the full list is written.  

`-s` reduces the flash used by the list, but does not by itself make the firmware fit on a 512kb board.  