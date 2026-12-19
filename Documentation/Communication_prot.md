Protokoll: 

leader: pc
follower: avr

pc -> avr : 
one byte consisting of desired motor speed (5-120 rpm)

avr -> pc : 
‘K’ : kommandot accepterades
‘E’: ogiltigt hastighetskommando

ex: 

PC skickar 60 till AVR
AVR tar emot 60, kontrollerar att värdet är mellan 5 och 120
AVR skickar ‘K’ till PC vilket bekräftar att kommandot accepterades

60 är en uint8_t

vid milestone 5 så kan svaret AVR skickar faktiskt innehålla uppmätta motorhastigheten


kolla ifall detta funkar: 

gcc -Wall -Wextra main.c serialport.c -o pc_protocol.exe
cygwin terminal

kör först med sent=60, ska funka
sen testa med 4, 5, 121 och 120