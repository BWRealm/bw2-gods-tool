#pragma once
#include "pch.h"

class TerminalBean
{
public:
	TerminalBean()
	{
	}
	TerminalBean(float duration)
	{
		this->lifeSpan = duration;
	}
	~TerminalBean()
	{
	}
	float __thiscall GetLifeSpan() {
		return this->lifeSpan;
	}
	void __thiscall SetLifeSpan(float lifeSpan) {
		this->lifeSpan = lifeSpan;
	}
protected:
	float lifeSpan;
private:
};

class CameraShakeBean : public TerminalBean {
public:

	CameraShakeBean() {
	}
	CameraShakeBean(float duration) {
		this->lifeSpan = duration;
	}
	~CameraShakeBean() {

	}
	std::vector<CameraShakeBean> beanList;
	void __thiscall ProcessBeans() {
		for (auto bean : beanList) {
			if ((bean.GetLifeSpan() + 0.45) < (float)(clock() / CLOCKS_PER_SEC)) {
				beanList.clear();
				beanList.shrink_to_fit();
				GCamera__TriggerEarthQuakePWave(0);
			}
		}
	}
	void __thiscall TerminateBeans() {
		for (auto bean : beanList) {
			beanList.clear();
			beanList.shrink_to_fit();
		}
		GCamera__TriggerEarthQuakePWave(0);
	}
protected:
private:
};
