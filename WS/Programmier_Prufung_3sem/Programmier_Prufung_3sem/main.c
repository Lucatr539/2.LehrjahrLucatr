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
* Autor    : Luca Trosch
* Erstellt : 16.12.2026
*
* Projekt  : Programmier_Prufung_3sem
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
#include <stdint.h>
#include <stdbool.h>

//Hardwareregister
#define DDR_LED                         DDRA
#define PORT_LED                        PORTA
#define PORT_IN_SCHALTER                PINC

#define ALL_OUTPUT                      0xFF

//Input-Masken
#define IN_MASKE_KNOPF_1                 (1<<0)
#define IN_MASKE_KNOPF_2                 (1<<1)
#define IN_MASKE_KNOPF_4                 (1<<2)
#define IN_MASKE_KNOPF_8                 (1<<3)
#define IN_MASKE_TEMPERATUR              (1<<4)
#define IN_MASKE_ON_OFF                  (1<<5)



//Output-Masken
#define OUT_MASKE_STUFE1                (1<<0)
#define OUT_MASKE_STUFE2                (1<<1)
#define OUT_MASKE_STUFE3                (1<<2)
#define OUT_MASKE_STUFE4                (1<<3)
#define OUT_MASKE_STUFE5                (1<<4)
#define OUT_MASKE_GROSS                 (1<<5)
#define OUT_MASKE_HEISS                 (1<<6)
#define OUT_MASKE_POWER                 (1<<7)





int main(void)
{
    //In Variablen
    uint8_t inSchalter   = 0;
    bool    inOnOff      = 0;
    bool    inTemperatur = 0;
    bool    inKnopf1     = 0;
    bool    inKnopf2     = 0;
    bool    inKnopf4     = 0;
    bool    inKnopf8     = 0;
    
    
    //Out Variablen
    bool    outPower     = 0;
    bool    outHeiss     = 0;
    uint8_t flagoutGross = 0;
    bool    outStufe1    = 0;
    bool    outStufe2    = 0;
    bool    outStufe3    = 0;
    bool    outStufe4    = 0;
    bool    outStufe5    = 0;
    
    
    //Hardware initialisieren
    DDR_LED = ALL_OUTPUT;
    
    while (1) 
    {
        //Eingabe
        // Alle Eingänge einlesen
        inSchalter = PORT_IN_SCHALTER;
        inOnOff = (inSchalter & IN_MASKE_ON_OFF);
        inTemperatur = (inSchalter & IN_MASKE_TEMPERATUR);
        inKnopf1 = (inSchalter & IN_MASKE_KNOPF_1);
        inKnopf2 = (inSchalter & IN_MASKE_KNOPF_2);
        inKnopf4 = (inSchalter & IN_MASKE_KNOPF_4);
        inKnopf8 = (inSchalter & IN_MASKE_KNOPF_8);
        
        //Verarbeitung
        
        outPower = inOnOff;
        outHeiss = (inOnOff && inTemperatur);
        if(inOnOff &(inKnopf1 && inKnopf2 && inKnopf4 && inKnopf8))
        {
            flagoutGross = 1;
        }
        if(inOnOff == 0)
        {
            flagoutGross = 0;
        }
        
        if (inOnOff &(inKnopf2 | inKnopf4 | inKnopf8))
        {
            outStufe1 = 1;
        } 
        else
        {
            outStufe1 = 0;
        }

        if (inOnOff &(inKnopf4 | inKnopf8))
        {
            outStufe2 = 1;
        }
        else
        {
            outStufe2 = 0;
        }
        
        if (inOnOff &((inKnopf2 & inKnopf4) | inKnopf8))
        {
            outStufe3 = 1;
        }
        else
        {
            outStufe3 = 0;
        }
        
        if (inOnOff & inKnopf8)
        {
            outStufe4 = 1;
        }
        else
        {
            outStufe4 = 0;
        }
        
        if (inOnOff &(inKnopf1 && inKnopf2 && inKnopf4 && inKnopf8))
        {
            outStufe5 = 1;
        }
        else
        {
            outStufe5 = 0;
        }
        
        
        //Ausgabe
        
        PORT_LED = (outPower     * OUT_MASKE_POWER)  |
                   (outHeiss     * OUT_MASKE_HEISS)  |
                   (flagoutGross * OUT_MASKE_GROSS)  |
                   (outStufe1    * OUT_MASKE_STUFE1) |
                   (outStufe2    * OUT_MASKE_STUFE2) |
                   (outStufe3    * OUT_MASKE_STUFE3) |
                   (outStufe4    * OUT_MASKE_STUFE4) |
                   (outStufe5    * OUT_MASKE_STUFE5);
        
        
        
        
    }// end while
}// end main

