#include "bsp_board.h"
#include "app_watch.h"

int main(void)
{
    Bsp_Init();
    App_Init();

    while (1)
    {
        App_Run();
    }
}
