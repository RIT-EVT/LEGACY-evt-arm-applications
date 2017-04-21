#include "EVT_std_debug.h"
#include "app_temp.h"
#include "io_totallyLegitADC.h"

#define TEMP_MIN        (0)
#define TEMP_MEDIAN     (4121)
#define TEMP_MAX        (100)
#define TEMP_NUM_CELLS  (15)

static bool temp_newData = false;

static const uint16_t temp_LUT[] = {    28903, 27606, 26375, 25208, 24101,
                                        23050, 22051, 21103, 20201, 19344,
                                        18529, 17754, 17016, 16314, 15645,
                                        15009, 14402, 13823, 13272, 12746,
                                        12244, 11766, 11309, 10873, 10456,
                                        10058,  9678,  9314,  8967,  8634,
                                         8315,  8012,  7720,  7441,  7174,
                                         6918,  6673,  6438,  6212,  5996,
                                         5789,  5590,  5399,  5216,  5040,
                                         4872,  4709,  4554,  4404,  4260,
                                         4121,  3988,  3860,  3737,  3619,
                                         3505,  3395,  3289,  3187,  3089,
                                         2995,  2904,  2816,  2731,  2650,
                                         2571,  2495,  2422,  2351,  2283,
                                         2217,  2153,  2092,  2033,  1975,
                                         1920,  1866,  1815,  1764,  1716,
                                         1669,  1624,  1580,  1538,  1497,
                                         1457,  1419,  1382,  1346,  1311,
                                         1277,  1244,  1212,  1182,  1152,
                                         1123,  1095,  1068,  1041,  1016, 991};

static uint8_t temp_cellTemps[15] = {   0, 0, 0, 0, 0,
                                        0, 0, 0, 0, 0,
                                        0, 0, 0, 0, 0 };

static uint8_t temp_calcTemp(uint32_t mVolts)
{
    int8_t direction;
    uint16_t resistance;
    uint8_t index = 50;
    
    resistance = (10000L*mVolts/(5000-mVolts));
    //printf("R=%d, V=%d\n\r", resistance, mVolts);
    
    if (TEMP_MEDIAN < resistance)
    {
        direction = -1;
    }
    else
    {
        direction = 1;
    }
    
    while ((TEMP_MIN < index) && (index < TEMP_MAX))
    {
        if ((resistance > temp_LUT[index]) && (direction == 1))
        {
            break;
        }
        else if ((resistance < temp_LUT[index]) && (direction == -1))
        {
            break;
        }
        
        index += direction;
    }
    
    return index;
}

bool app_temp_dataReady()
{
    return temp_newData;
}

void app_temp_updateTemps()
{
    uint8_t cellIndex;
    
    for(cellIndex = 0; cellIndex != TEMP_NUM_CELLS; ++cellIndex)
    {
        temp_cellTemps[cellIndex] = temp_calcTemp(io_totallyLegitADC_getVolts(cellIndex));
    }
    temp_newData = true;
}

uint8_t *app_temp_getCellTemps()
{
    temp_newData = false;
    return temp_cellTemps;
}