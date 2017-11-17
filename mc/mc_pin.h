/*
 * file: mc_pin.h
 */

#ifndef MC_PIN_H
#define MC_PIN_H

#include "stdint.h"

namespace MC {

enum class PORT {
   A,
   B,
   C,
   D,
};

typedef struct PIN {
   PORT port;
   uint8_t pin_number;
};

constexpr PIN PA0 = {A, 0};
constexpr PIN PA1 = {A, 1};
constexpr PIN PA2 = {A, 2};
constexpr PIN PA3 = {A, 3};
constexpr PIN PA4 = {A, 4};
constexpr PIN PA5 = {A, 5};
constexpr PIN PA6 = {A, 6};
constexpr PIN PA7 = {A, 7};
constexpr PIN PA8 = {A, 8};
constexpr PIN PA9 = {A, 9};
constexpr PIN PA10 = {A, 10};
constexpr PIN PA11 = {A, 11};
constexpr PIN PA12 = {A, 12};
constexpr PIN PA13 = {A, 13};
constexpr PIN PA14 = {A, 14};
constexpr PIN PA15 = {A, 15};
constexpr PIN PB0 = {B, 0};
constexpr PIN PB1 = {B, 1};
constexpr PIN PB2 = {B, 2};
constexpr PIN PB3 = {B, 3};
constexpr PIN PB4 = {B, 4};
constexpr PIN PB5 = {B, 5};
constexpr PIN PB6 = {B, 6};
constexpr PIN PB7 = {B, 7};
constexpr PIN PB8 = {B, 8};
constexpr PIN PB9 = {B, 9};
constexpr PIN PB10 = {B, 10};
constexpr PIN PB11 = {B, 11};
constexpr PIN PB12 = {B, 12};
constexpr PIN PB13 = {B, 13};
constexpr PIN PB14 = {B, 14};
constexpr PIN PB15 = {B, 15};
constexpr PIN PC0 = {C, 0};
constexpr PIN PC1 = {C, 1};
constexpr PIN PC2 = {C, 2};
constexpr PIN PC3 = {C, 3};
constexpr PIN PC4 = {C, 4};
constexpr PIN PC5 = {C, 5};
constexpr PIN PC6 = {C, 6};
constexpr PIN PC7 = {C, 7};
constexpr PIN PC8 = {C, 8};
constexpr PIN PC9 = {C, 9};
constexpr PIN PC10 = {C, 10};
constexpr PIN PC11 = {C, 11};
constexpr PIN PC12 = {C, 12};
constexpr PIN PC13 = {C, 13};
constexpr PIN PC14 = {C, 14};
constexpr PIN PC15 = {C, 15};
constexpr PIN PD0 = {D, 0};
constexpr PIN PD1 = {D, 1};
constexpr PIN PD2 = {D, 2};
constexpr PIN PD3 = {D, 3};
constexpr PIN PD4 = {D, 4};
constexpr PIN PD5 = {D, 5};
constexpr PIN PD6 = {D, 6};
constexpr PIN PD7 = {D, 7};
constexpr PIN PD8 = {D, 8};
constexpr PIN PD9 = {D, 9};
constexpr PIN PD10 = {D, 10};
constexpr PIN PD11 = {D, 11};
constexpr PIN PD12 = {D, 12};
constexpr PIN PD13 = {D, 13};
constexpr PIN PD14 = {D, 14};
constexpr PIN PD15 = {D, 15};

}

#endif // MC_PIN_H
