template <class T>
class iAvg {
private:
	unsigned long _samples;
	T average;
public:
	inline iAvg() {
		reset();
	};
	inline T reset() {
		T ret = average;
		_samples = 0;
		average = 0;
		return ret;
	}
	inline T add(T value) {
		_samples++;
		if (!_samples) return average;
		average = average + ((value - average) / _samples);
		return average;
	};
	inline unsigned long samples() {return _samples;}
};