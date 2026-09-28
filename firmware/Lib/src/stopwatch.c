#include "stopwatch.h"


void SW_Init(StopwatchTypedef* sw){
    sw->Last = 0;
    sw->Count  = 0;
    sw->Running = 0;
    sw->Start = SW_Start;
    sw->Read = SW_Read ; 
    sw->Reset = SW_Reset;
    sw->Stop = SW_Stop;
}
void SW_Start(StopwatchTypedef* sw){
    sw->Running = 1;
    sw->Last = MasterCounter;
}
uint32_t SW_Read (StopwatchTypedef* sw){
    if(sw->Running){
        return sw->Count + (MasterCounter - sw->Last);
    }
    return sw->Count;
}
void SW_Reset(StopwatchTypedef* sw){
    sw->Count = 0;
    sw->Last = MasterCounter;
}
void SW_Stop(StopwatchTypedef* sw){
    if(sw->Running){
        sw->Count += (MasterCounter - sw->Last);
        sw->Running = 0;
    }
}