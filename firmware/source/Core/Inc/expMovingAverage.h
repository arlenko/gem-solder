/*
 * expMovingAverage.h
 *
 *  Created on: 8 Oct 2019
 *      Author: ralim
 */

#ifndef INC_EXPMOVINGAVERAGE_H_
#define INC_EXPMOVINGAVERAGE_H_

template <class T, uint8_t weighting> struct expMovingAverage {
  int32_t sum;
  void    update(T const val) { sum = ((val * weighting) + (sum * (256 - weighting))) / 256; }

  T average() const { return sum; }
};

// Same exponential moving average, but keeping 8 fractional bits of state.
// The integer variant above stalls up to 256/weighting counts below any value
// it approaches from below (the truncated update is a fixed point), so it can
// never actually report its input. Rounding the output of this variant lets it
// reach the input value.
template <class T, uint8_t weighting> struct expMovingAverageQ8 {
  int32_t sum; // Average in 8.8 fixed point
  void    update(T const val) {
    sum = (int32_t)(((int64_t)val * 256 * weighting + (int64_t)sum * (256 - weighting)) / 256);
  }

  T average() const { return (T)((sum + 128) / 256); } // round to nearest
};

#endif /* INC_EXPMOVINGAVERAGE_H_ */
