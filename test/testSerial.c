#include "serial.h"
#include <util/delay.h>

int main(void){
    initUART(9600);
    while(1){
        transmitUARTStr("hello\n");
        _delay_ms(100);
    }
    return 0;
}
