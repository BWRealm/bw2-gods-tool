#include "bridge.h"

#define _USE_MATH_DEFINES
#define M_PI 3.14159265358979323846

loc* streetMouseLoc;
DWORD StreetFormatTick_Orig;
void*(__cdecl* bw2Alloc)(int size);
void(__thiscall* bw2EnlargeLocDequeue)(void* thisPtr, int somethingUsually1SoPutThatInHerePls);
float(__stdcall* bw2GetLocationY)(float x, float y);

__declspec(naked) void StreetFormatTickAsm() {
	__asm {
		pushad
		mov eax, [esp + 0x20 + 4]
		lea ecx, [ecx + 0x100]
		push eax
		push ecx
		call StreetMod
		test al, al
		popad
		je end

		push[esp + 4]
		call[StreetFormatTick_Orig]

	end:
		pushad
		lea ecx, [ecx + 0x100]
		push ecx
		call StreetModPost
		popad

		ret 4
	}
}

constexpr long double operator"" _deg(long double deg) { return deg / 180.0 * M_PI; }

struct loc {
	float x;
	float y;
	float z;

	void calcY() { y = (*bw2GetLocationY)(x, z); }

	loc operator-(const loc& rhs) const { return loc{x - rhs.x, y - rhs.y, z - rhs.z}; }
	loc operator+(const loc& rhs) const { return loc{x + rhs.x, y + rhs.y, z + rhs.z}; }
	loc operator*(float f) const { return loc{x * f, y * f, z * f}; }
	loc operator/(float f) const { return loc{x / f, y / f, z / f}; }
	bool operator!=(const loc& rhs) const { return x != rhs.x || y != rhs.y || z != rhs.z; }
	float len2d() const { return std::sqrt(x * x + z * z); }
	float len2dSquare() const { return x * x + z * z; }
	void rotate2D(float a) {
		// x = x cos(a) - y sin(a)
		// y = x sin(a) + y cos(a)
		float nx = x * std::cos(a) - z * sin(a);
		float nz = x * std::sin(a) + z * cos(a);
		x = nx;
		z = nz;
	}

	static loc* alloc() {
		return (loc*)(*bw2Alloc)(
		    0xC); // native all purpose alloc function i believe, but this is how the game allocs locs
	}
};

// more like locDequeue. actually a part of a larger struct (+0x100 offset), but we dont need any of that.
// should be used as a ring buffer, but im too lazy for that, so i just make it larger when i need.
// i dont even know why this is a dequeue. its not like you can delete from the beginning of your street.
struct alignas(8) locList {
	long unknown;
	loc** arr; // pointer to array of loc pointers. gureat.
	long arrSize;
	long arrStart;
	long arrN; // the first 5 seem to always be the same, the 6th is the first different one

	loc*& operator[](int i) { return arr[(arrStart + i) % arrSize]; }

	// forcefully adds this location to the end of the queue
	bool forceAdd(loc& rhs) {
		rhs.calcY();

		if (arrN + 1 >= arrSize) enlarge(1);
		if (!arr || !bw2::roadReady(arrSize, arrStart, arrN) || arrN >= arrSize) return false;
		int nextFree = (arrStart + arrN) % arrSize;

		// try to recycle if possible, apparently they only get deleted at the end
		if (arr[nextFree] == NULL) {
			loc* newLoc = loc::alloc();
			if (!newLoc) return false;
			*newLoc = rhs;
			arr[nextFree] = newLoc;
		} else {
			*arr[nextFree] = rhs;
		}

		arrN++;
		return true;
	}

	// adds this location to the end of the queue; also fills in the gaps if the location is too far away
	inline void add(loc& rhs) {
		constexpr float MAX_DISTANCE = 2.0f;

		if (!arr || !bw2::roadReady(arrSize, arrStart, arrN) || !(*this)[arrN - 1]) return;
		loc last = *(*this)[arrN - 1];

		loc vec = rhs - last;
		float dist = vec.len2d();
		if (!std::isfinite(dist) || dist < 0.001f || dist > 8192) return;
		vec = vec / dist;

		for (float step = 0; step < dist; step += MAX_DISTANCE) {
			loc filler = last + vec * step;
			if (!forceAdd(filler)) return;
		}
		forceAdd(rhs);
	}

	void shave(int n = 4) {
		if (arrN > n) arrN = n;
	}

	void enlarge(int n) {
		(*bw2EnlargeLocDequeue)(this, 1); // i dont know what the 1 stands for. bit they allways call it with
		                                  // 1
	}
};

enum Mode {
	STRAIGHT_LINE,
	V_SHAPE,
	U_SHAPE,
	HALF_CIRCLE,

	LAST
};

void modLine(locList* list, loc mouseEnd, bool mirror, bool side, float data) {
	// simple, replace 6 (or largest if <= 6) with target (mouse end)
	if (list->arrN < 5)
		list->forceAdd(mouseEnd);
	else {
		list->shave();
		list->add(mouseEnd);
	}
}

void modV(locList* list, loc mouseEnd, bool mirror, bool side, float data) {
	// modify data for our purpose (scaling)
	data = data / 10 + 1;

	loc start = *list->arr[list->arrStart];
	loc end = mouseEnd;

	loc vec = end - start;
	loc halfVec = vec / 2;
	loc midLoc = start + halfVec;
	halfVec = halfVec * data;

	list->shave();

	// math is hard, yo
	// height of a triangle with 45° sides is conveniently g/2, so we only have to rotate the halfVec

	halfVec.rotate2D((float)(side ? 90.0_deg : -90.0_deg));
	loc resultLoc = midLoc + halfVec;

	list->add(resultLoc);
	list->add(end);

	if (mirror) {
		// rot the other way around, aka 180 from where we are
		halfVec.x = -halfVec.x;
		halfVec.z = -halfVec.z;
		loc resultLoc = midLoc + halfVec;

		list->add(resultLoc);
		list->add(start);
	}
}

void modU(locList* list, loc mouseEnd, bool mirror, bool side, float data) {
	// modify data for our purpose (scaling)
	data = data / 10 + 1;

	loc start = *list->arr[list->arrStart];
	loc end = mouseEnd;

	loc vec = end - start;
	loc halfVec = vec / 2 * data;

	list->shave();

	halfVec.rotate2D((float)(side ? 90.0_deg : -90.0_deg));
	loc loc1 = start + halfVec;
	loc loc2 = end + halfVec;
	list->add(loc1);
	list->add(loc2);
	list->add(end);

	if (mirror) {
		halfVec.x = -halfVec.x;
		halfVec.z = -halfVec.z;
		loc loc3 = start + halfVec;
		loc loc4 = end + halfVec;
		list->add(loc4);
		list->add(loc3);
		list->add(start);
	}
}

void modHalfCircle(locList* list, loc mouseEnd, bool mirror, bool side, float data) {
	loc start = *list->arr[list->arrStart];
	loc end = mouseEnd;

	loc vec = start - end;
	loc halfVec = vec / 2;
	float angle = std::atan2(halfVec.z, halfVec.x);
	loc midLoc = end + halfVec;

	list->shave();

	constexpr float RESOLUTION = 1.5f;

	float r = halfVec.len2d();
	float umfang = (float)(r * M_PI); // 2*r*pi / 2 cause half circle = r*pi
	int N = (int)(umfang / RESOLUTION);

	for (int i = 0; i < N; i++) {
		float rad = (float)(angle + M_PI * (side ? i : -i) / N);
		loc step = midLoc + loc{r * std::cos(rad), 0, r * std::sin(rad)};
		list->add(step);
	}

	list->add(end);

	if (mirror) {
		for (int i = N - 1; i >= 0; i--) {
			float rad = (float)(angle + M_PI * (side ? -i : i) / N);
			loc step = midLoc + loc{r * std::cos(rad), 0, r * std::sin(rad)};
			list->add(step);
		}
		list->add(start);
	}
}

int currMode = Mode::STRAIGHT_LINE;
unsigned int currState = 0;
float currData = 0;
loc lastMouse;

/*
 * Can return false to skip the original bw2 call.
 * However, this call is responsible for large parts of the passability checks,
 * so instead the mouseLoc parameter is changed to avoid syncing with the actual mouse position
 */
bool __stdcall StreetMod(locList* list, loc* mouseLoc) {
	if (!list || !list->arr || !streetMouseLoc || !mouseLoc ||
	    !bw2::roadReady(list->arrSize, list->arrStart, list->arrN) || !(*list)[0] ||
	    !(*list)[list->arrN - 1] || (list->arrN >= 4 && !(*list)[3]))
		return true;
	loc mouseEnd = *streetMouseLoc;
	const float distance = (mouseEnd - *(*list)[0]).len2d();
	if (!std::isfinite(distance) || distance > 8192) return true;
	SHORT shift = GetAsyncKeyState(VK_SHIFT);
	bool noChange = false;
	if (shift & 0x8000) {
		bool changed = false;
		SHORT changeMode = GetAsyncKeyState(0x34);
		SHORT changeState = GetAsyncKeyState(0x31);
		SHORT changeData1 = GetAsyncKeyState(0x32);
		SHORT changeData2 = GetAsyncKeyState(0x33);
		if (changeMode & 0x8000) {
			currMode++;
			if (currMode == Mode::LAST) currMode = Mode::STRAIGHT_LINE;
			changed = true;
		} else if (changeState & 0x8000) {
			currState++;
			if (currState > 3) currState = 0;
			changed = true;
		} else if (changeData1 & 0x8000) {
			currData = std::min(100.0f, currData + 1.0f);
			changed = true;
		} else if (changeData2 & 0x8000) {
			currData = std::max(-100.0f, currData - 1.0f);
			changed = true;
		}
		if (changed || mouseEnd != lastMouse) {
			lastMouse = mouseEnd;
			switch (currMode) {
			case STRAIGHT_LINE:
				modLine(list, mouseEnd, currState == 3, currState & 1, currData);
				break;
			case V_SHAPE:
				modV(list, mouseEnd, currState == 3, currState & 1, currData);
				break;
			case U_SHAPE:
				modU(list, mouseEnd, currState == 3, currState & 1, currData);
				break;
			case HALF_CIRCLE:
				modHalfCircle(list, mouseEnd, currState == 3, currState & 1, currData);
				break;
			default:
				break;
			}
		}
		noChange = true;
	} else {
		currData = 0;
	}
	// return true;

	if (noChange && list->arr && bw2::roadReady(list->arrSize, list->arrStart, list->arrN) &&
	    (*list)[list->arrN - 1])
		*mouseLoc = *(*list)[list->arrN - 1];
	return true;
}

/*
 * part of an earlier idea, not currently used
 */
void __stdcall StreetModPost(locList* list) {}

void bw2::setRoads(bool enabled) {
	const DWORD base = reinterpret_cast<DWORD>(GetModuleHandle(nullptr));
	streetMouseLoc = reinterpret_cast<loc*>(base + 0x154DFD0);
	bw2Alloc = reinterpret_cast<decltype(bw2Alloc)>(base + 0x6D34B9);
	bw2EnlargeLocDequeue = reinterpret_cast<decltype(bw2EnlargeLocDequeue)>(base + 0x1FF400);
	bw2GetLocationY = reinterpret_cast<decltype(bw2GetLocationY)>(base + 0x5F3050);
	if (enabled)
		assm::RedirectCall(0x1DE92A, &StreetFormatTick_Orig, &StreetFormatTickAsm);
	else if (StreetFormatTick_Orig)
		assm::RedirectCall(0x1DE92A, nullptr, reinterpret_cast<void*>(StreetFormatTick_Orig));
}
