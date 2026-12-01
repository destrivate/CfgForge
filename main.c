#include "include/cfgforge.h"
#include <stdio.h>

int main(void){
    Cfg* cfg;

    if (!cfg_load(cfg,"test.cf")){
        printf("[CfgForge] Occurred at load file!");
        return 0;
    }

    // How to create key-value?
    // KEY=VALUE
    cfg_set(cfg,"hello","world");

    // How to delete key-value?
    cfg_del(cfg,"hello");


    if (!cfg_save(cfg)){
        printf("[CfgForge] Occurred error at save file!");
        return 0;
    }

    cfg_free(cfg);

    return 0;
}