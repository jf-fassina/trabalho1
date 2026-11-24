// DONE:
#ifndef __RANDOM_H
#define __RANDOM_H
// algum comedia definiu random como _random_h

#include <random>

class Random {
public:
 static std::mt19937& rng();
};

#endif
