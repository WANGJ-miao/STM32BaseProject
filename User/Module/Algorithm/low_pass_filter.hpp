#pragma once

class LowPassFilter {
  public:
	LowPassFilter(float alpha);
	float update(float new_value);
	
  private:
	float alpha_;
	float value_;
	bool initialized_;
};
