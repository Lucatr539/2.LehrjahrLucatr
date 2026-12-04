/*
 * EVA_Ubung.c
 *
 * Created: 04.12.2026 10:35:35
 * Author : LucTrsh
 */ 

#include <avr/io.h>
#include <stdbool.h>

#define IN_SCHALTER                 PINC
#define LED_LOW_BYTE                PORTA
#define IN_SCHALTER_WOHNZIMMER      (1 << 0)
#define IN_SCHALTER_BAD             (1 << 2)
#define IN_SCHALTER_1OG             (1 << 4)
#define IN_SCHALTER_2OG             (1 << 5)
#define IN_SCHALTER_EG              (1 << 6)
#define IN_SCHALTER_LICHTSENS       (1 << 7)

#define OUT_LED_WOHNZIMMER      0b00000001
#define OUT_LED_BAD             0b00000010
#define OUT_LED_SPIEGEL         0b00000100
#define OUT_LED_EG              0b01000000
#define OUT_LED_OG              0b10000000


int main(void)
{
    bool inWohnzimmer           = 0;
    bool inBad                  = 0;
    bool in1Og                  = 0;
    bool in2Og                  = 0;
    bool inEg                   = 0;
    bool inLichtSens            = 0;
    
    bool outWohnzimmer          = 0;
    bool outBad                 = 0;
    bool outSpiegel             = 0;
    bool outEg                  = 0;
    bool outOg                  = 0;
    
    
    while (1) 
    {
        //EINGABE
        inWohnzimmer = (IN_SCHALTER & IN_SCHALTER_WOHNZIMMER);
        inBad = (IN_SCHALTER & IN_SCHALTER_BAD);
        in1Og = (IN_SCHALTER & IN_SCHALTER_1OG);
        in2Og = (IN_SCHALTER & IN_SCHALTER_2OG);
        inEg = (IN_SCHALTER & IN_SCHALTER_EG);
        inLichtSens = (IN_SCHALTER & IN_SCHALTER_LICHTSENS);
        
        //VERAREITUNG
        outWohnzimmer = inWohnzimmer;
        outBad = inBad;
        outSpiegel = inBad;
        outOg = (in1Og|in2Og|inEg) & !inLichtSens;
        outEg = (in1Og|in2Og|inEg) & !inLichtSens;
        
        //AUSGABE
        PORTA = (outWohnzimmer * OUT_LED_WOHNZIMMER)|(outBad * OUT_LED_BAD)|(outOg * OUT_LED_OG)|(outEg * OUT_LED_EG)|(outSpiegel * OUT_LED_SPIEGEL);
        
    }
}

