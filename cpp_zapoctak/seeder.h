#pragma once
class seeder {
private:
	static long seed;
public:
	static long getSeed() {
		return seed++;
	}
};
