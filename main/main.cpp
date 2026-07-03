#include <stdio.h>
#include "app.hpp"

extern "C" void app_main(void)
{
    printf("smart music system\n");
    Application app;
    app.run();
}
