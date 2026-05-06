#pragma once
#define _USE_MATH_DEFINES
#include <math.h>
class Easing {

public:
	//----------------------------------------
	// --- イージング関数の定義 ---
	//----------------------------------------

	// Sine
	static float EaseInSine(float x) {
		return 1.0f - cosf((x * (float)M_PI) / 2.0f);
	} 

	static float EaseOutSine(float x) { 
		return sinf((x * (float)M_PI) / 2.0f); 
	}

	static float EaseInOutSine(float x) { 
		return -(cosf((float)M_PI * x) - 1) / 2.0f;
	}

	// Quad
	static float EaseInQuad(float x) { 
		return x * x;
	}

	static float EaseOutQuad(float x) { return 1.0f - (1.0f - x) * (1.0f - x); }

	static float EaseInOutQuad(float x) { return x < 0.5f ? 2.0f * x * x : 1.0f - powf(-2.0f * x + 2.0f, 2.0f) / 2.0f; }

	// Cubic
	static float EaseInCubic(float x) { return x * x * x; }

	static float EaseOutCubic(float x) { return 1.0f - powf(1.0f - x, 3.0f); }

	static float EaseInOutCubic(float x) { return x < 0.5f ? 4.0f * x * x * x : 1.0f - powf(-2.0f * x + 2.0f, 3.0f) / 2.0f; }

	// Quart
	static float EaseInQuart(float x) { return x * x * x * x; }

	static float EaseOutQuart(float x) { return 1 - powf(1 - x, 4); }

	static float EaseInOutQuart(float x) { return x < 0.5 ? 8 * x * x * x * x : 1 - powf(-2 * x + 2, 4) / 2; }

	// Quint
	static float EaseInQuint(float x) { return x * x * x * x * x; }

	static float EaseOutQuint(float x) { return 1 - powf(1 - x, 5); }

	static float EaseInOutQuint(float x) { return x < 0.5 ? 16 * x * x * x * x * x : 1 - powf(-2 * x + 2, 5) / 2; }

	// Expo
	static float EaseInExpo(float x) { return x == 0.0f ? 0.0f : powf(2.0f, 10.0f * x - 10.0f); }

	static float EaseOutExpo(float x) { return x == 1.0f ? 1.0f : 1.0f - powf(2.0f, -10.0f * x); }

	static float EaseInOutExpo(float x) { return x == 0.0f ? 0.0f : x == 1.0f ? 1.0f : x < 0.5f ? powf(2.0f, 20.0f * x - 10.0f) / 2.0f : (2.0f - powf(2.0f, -20.0f * x + 10.0f)) / 2.0f; }

	// Circ
	static float EaseInCirc(float x) { return 1 - sqrtf(1 - x * x); }

	static float EaseOutCirc(float x) { return sqrtf(1 - (x - 1) * (x - 1)); }

	static float EaseInOutCirc(float x) { return x < 0.5 ? (1 - sqrtf(1 - (2 * x) * (2 * x))) / 2 : (sqrtf(1 - (-2 * x + 2) * (-2 * x + 2)) + 1) / 2; }

	// Back
	static float EaseInBack(float x) {
		const float c1 = 1.70158f;
		const float c3 = c1 + 1.0f;

		return c3 * x * x * x - c1 * x * x;
	}

	static float EaseOutBack(float x) {
		const float c1 = 1.70158f;
		const float c3 = c1 + 1.0f;
		return 1.0f + c3 * powf(x - 1.0f, 3.0f) + c1 * powf(x - 1.0f, 2.0f);
	}

	static float EaseInOutBack(float x) {
		const float c1 = 1.70158f;
		const float c2 = c1 * 1.525f;

		return x < 0.5 ? (powf(2 * x, 2) * ((c2 + 1) * 2 * x - c2)) / 2 : (powf(2 * x - 2, 2) * ((c2 + 1) * (x * 2 - 2) + c2) + 2) / 2;
	}

	// Elastic
	static float EaseInElastic(float x) {
		const float c4 = (2.0f * (float)M_PI) / 3.0f;
		return x == 0.0f ? 0.0f : x == 1.0f ? 1.0f : -powf(2.0f, 10.0f * x - 10.0f) * sinf((x * 10.0f - 10.75f) * c4);
	}

	static float EaseOutElastic(float x) {
		const float c4 = (2.0f * (float)M_PI) / 3.0f;
		return x == 0.0f ? 0.0f : x == 1.0f ? 1.0f : powf(2.0f, -10.0f * x) * sinf((x * 10.0f - 0.75f) * c4) + 1.0f;
	}

	static float EaseInOutElastic(float x) {
		const float c5 = (2.0f * (float)M_PI) / 4.5f;
		return x == 0.0f   ? 0.0f
		       : x == 1.0f ? 1.0f
		       : x < 0.5f  ? -(powf(2.0f, 20.0f * x - 10.0f) * sinf((20.0f * x - 11.125f) * c5)) / 2.0f
		                   : (powf(2.0f, -20.0f * x + 10.0f) * sinf((20.0f * x - 11.125f) * c5)) / 2.0f + 1.0f;
	}

	// Bounce
	static float EaseInBounce(float x) { return 1.0f - EaseOutBounce(1.0f - x); }

	static float EaseOutBounce(float x) {
		const float n1 = 7.5625f;
		const float d1 = 2.75f;
		if (x < 1.0f / d1) {
			return n1 * x * x;
		} else if (x < 2.0f / d1) {
			return n1 * (x -= 1.5f / d1) * x + 0.75f;
		} else if (x < 2.5f / d1) {
			return n1 * (x -= 2.25f / d1) * x + 0.9375f;
		} else {
			return n1 * (x -= 2.625f / d1) * x + 0.984375f;
		}
	}

	static float EaseInOutBounce(float x) { return x < 0.5f ? (1.0f - EaseOutBounce(1.0f - 2.0f * x)) / 2.0f : (1.0f + EaseOutBounce(2.0f * x - 1.0f)) / 2.0f; }

	// 呼び出し関数
	static float GetValue(int type, float x) {
		switch (type) {
		case 0:
			return EaseInSine(x);
		case 1:
			return EaseOutSine(x);
		case 2:
			return EaseInOutSine(x);
		case 3:
			return EaseInQuad(x);
		case 4:
			return EaseOutQuad(x);
		case 5:
			return EaseInOutQuad(x);
		case 6:
			return EaseInCubic(x);
		case 7:
			return EaseOutCubic(x);
		case 8:
			return EaseInOutCubic(x);
		case 9:
			return EaseInQuart(x);
		case 10:
			return EaseOutQuart(x);
		case 11:
			return EaseInOutQuart(x);
		case 12:
			return EaseInQuint(x);
		case 13:
			return EaseOutQuint(x);
		case 14:
			return EaseInOutQuint(x);
		case 15:
			return EaseInExpo(x);
		case 16:
			return EaseOutExpo(x);
		case 17:
			return EaseInOutExpo(x);
		case 18:
			return EaseInCirc(x);
		case 19:
			return EaseOutCirc(x);
		case 20:
			return EaseInOutCirc(x);
		case 21:
			return EaseInBack(x);
		case 22:
			return EaseOutBack(x);
		case 23:
			return EaseInOutBack(x);
		case 24:
			return EaseInElastic(x);
		case 25:
			return EaseOutElastic(x);
		case 26:
			return EaseInOutElastic(x);
		case 27:
			return EaseInBounce(x);
		case 28:
			return EaseOutBounce(x);
		case 29:
			return EaseInOutBounce(x);
		default:
			return x; // 範囲外なら等速
		}
	}

};
