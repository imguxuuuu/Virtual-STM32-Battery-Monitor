#include "scheduler.h"
#include "state_machine.h"

void Scheduler_Run(void)
{
    StateMachine_Update();
}
