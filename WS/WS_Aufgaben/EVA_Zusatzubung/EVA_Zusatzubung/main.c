/*********************************************************************************\
*
* MMMMMMMMMMMM   SSSSSSSSSSSS   WW   WW   WW   MECHATRONIK
* MM   MM   MM   SS             WW   WW   WW   SCHULE
* MM   MM   MM   SSSSSSSSSSSS   WW   WW   WW   WINTERTHUR
* MM   MM   MM             SS   WW   WW   WW
* MM   MM   MM   SSSSSSSSSSSS   WWWWWWWWWWWW   www.msw.ch
*
*
* Dateiname: main.c
*
* Autor    : Luca Troesch
* Erstellt : 04.12.2026
*
* Projekt  : EVA_Zusatzubung
* Hardware : ATmega2560 von Atmel
*
* Copyright: MSW, E2
*
* Beschreibung:
* =============
* Siehe Aufgabenstellung
*
* Portbelegung:
* =============
* Siehe Hardwarestruktur
*
\*********************************************************************************/

#include <avr/io.h>
#include <stdbool.h>
#include <stdint.h>

#define IN_MASKE_SENSOR           PINC
#define LED_MASKE_BYTE            PORTA
#define REGISTER_MASKE_A          0xFF
#define REGISTER_MASKE_C          0

#define IN_MASKE_SENSOR_ZEUGHAUSTR     (1 << 0)
#define IN_MASKE_SENSOR_WILDBACHSTRN   (1 << 1)
#define IN_MASKE_SENSOR_WILDBACHSTRS   (1 << 2)
#define IN_MASKE_SENSOR_OBERMUHLENSTRN (1 << 3)
#define IN_MASKE_SENSOR_OBERMUHLENSTRW (1 << 4)
#define IN_MASKE_SENSOR_MATTENBACHSTRW (1 << 5)
#define IN_MASKE_SENSOR_MATTENBACHSTRS (1 << 6)

#define OUT_MASKE_LED_ZEUGHAUS    0b00000001
#define OUT_MASKE_LED_WILDBACH    0b00000010
#define OUT_MASKE_LED_QUARTIER    0b00000100
#define OUT_MASKE_LED_OBERMUHLEN  0b00001000
#define OUT_MASKE_LED_MATTENBACH  0b00010000


int main(void)
{
    DDRA = REGISTER_MASKE_A;
    DDRC = REGISTER_MASKE_C;
    
    bool inSensorZeughausstr    = 0;
    bool inSensorWildbachstrN   = 0;
    bool inSensorWildbachstrS   = 0;
    bool inSensorObermuhlenstrN = 0;
    bool inSensorObermuhlenstrW = 0;
    bool inSensorMattenbachstrW = 0;
    bool inSensorMattenbachstrS = 0;
    
    bool outZeughausstr         = 0;
    bool outWildbachstr         = 0;
    bool outQuartier            = 0;
    bool outObermuhlenstr       = 0;
    bool outMattenbachstr       = 0;
    
    while (1) 
    {
        //EINGABE
        inSensorZeughausstr     = (IN_MASKE_SENSOR & IN_MASKE_SENSOR_ZEUGHAUSTR);
        inSensorWildbachstrN    = (IN_MASKE_SENSOR & IN_MASKE_SENSOR_WILDBACHSTRN);
        inSensorWildbachstrS    = (IN_MASKE_SENSOR & IN_MASKE_SENSOR_WILDBACHSTRS);
        inSensorObermuhlenstrN  = (IN_MASKE_SENSOR & IN_MASKE_SENSOR_OBERMUHLENSTRN);
        inSensorObermuhlenstrW  = (IN_MASKE_SENSOR & IN_MASKE_SENSOR_OBERMUHLENSTRW);
        inSensorMattenbachstrW  = (IN_MASKE_SENSOR & IN_MASKE_SENSOR_MATTENBACHSTRW);
        inSensorMattenbachstrS  = (IN_MASKE_SENSOR & IN_MASKE_SENSOR_MATTENBACHSTRS);
        
        
        //VERABEITUNG
        outZeughausstr          = inSensorZeughausstr;
        outWildbachstr          = inSensorWildbachstrN || inSensorWildbachstrS;
        outQuartier             = inSensorWildbachstrS;
        outObermuhlenstr        = inSensorObermuhlenstrN || inSensorObermuhlenstrW;
        outMattenbachstr        = inSensorMattenbachstrW || inSensorMattenbachstrS;
        
        //AUSGABE
        
        LED_MASKE_BYTE = 
        (outZeughausstr         * OUT_MASKE_LED_ZEUGHAUS) |
        (outWildbachstr         * OUT_MASKE_LED_WILDBACH) |
        (outQuartier            * OUT_MASKE_LED_QUARTIER) |
        (outObermuhlenstr       * OUT_MASKE_LED_OBERMUHLEN) |
        (outMattenbachstr       * OUT_MASKE_LED_MATTENBACH);
        
    }//End while
    
    
} // End main

