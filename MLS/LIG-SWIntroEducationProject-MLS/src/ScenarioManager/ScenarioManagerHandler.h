#pragma once
#include <nFramework/BaseManager.h>
#include <nFramework/nom/NOMMain.h>
#include <nFramework/mec/MECComponent.h>
#include <nFramework/nLineStream/NLineTstream.h>
#include <nFramework/nTimer/NTimer.h>


using namespace nframework;
using namespace nom;

class ScenarioManagerHandler {
public:
	ScenarioManagerHandler(nframework::BaseManager*, nframework::IMEBComponent*);
	~ScenarioManagerHandler();

public:
	void processMessage(std::shared_ptr<nframework::NOM>);
	void processSetScenario(std::shared_ptr<nframework::NOM>);
	void processSetSimulationMode(std::shared_ptr<nframework::NOM>);
	void FireCommand(std::shared_ptr<nframework::NOM> _cmd);
	
	int timerHandle = 0;

private:
	void initialize();
	void release();
	void startSimulationLoop();
	void stopSimulationLoop();
	void sendPeriodically();

	nframework::NTimer* nTimer;

private:
	nframework::BaseManager* userMgr;
	nframework::IMEBComponent* meb;

	nframework::nlinestream::NLineTstream ntcout{ nframework::nlinestream::Level::COUT };
	nframework::nlinestream::NLineTstream ntcerr{ nframework::nlinestream::Level::CERR };

	std::map<tstring, std::function<void(std::shared_ptr<nframework::NOM>)>> nomProcessorMap;
	std::shared_ptr<nframework::NOM> scenario;
};