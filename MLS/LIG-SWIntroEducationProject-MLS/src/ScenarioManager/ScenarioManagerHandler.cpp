#include "ScenarioManagerHandler.h"

#include "MLS.h"
#include "SingleShotPolicy.h"
#include "DoubleShotPolicy.h"

using namespace nframework;
using namespace nom;

/************************************************************************
	constructor / destructor
************************************************************************/
ScenarioManagerHandler::ScenarioManagerHandler(nframework::BaseManager* mgr, nframework::IMEBComponent* MEB)
	: userMgr(mgr), meb(MEB)
{
	initialize();
}

ScenarioManagerHandler::~ScenarioManagerHandler()
{
	release();
}

/************************************************************************
	initialize / release
************************************************************************/
void ScenarioManagerHandler::initialize()
{
	// SetScenario 
	std::function<void(std::shared_ptr<nframework::NOM>)> nomMsgScenario;
	nomMsgScenario = std::bind(&ScenarioManagerHandler::processSetScenario, this, std::placeholders::_1);
	nomProcessorMap.insert(std::make_pair(_T("SetScenario"), nomMsgScenario));

	// StartLaunch
	std::function<void(std::shared_ptr<nframework::NOM>)> nomMsgFireCommand;
	nomMsgFireCommand = std::bind(&ScenarioManagerHandler::FireCommand, this, std::placeholders::_1);
	nomProcessorMap.insert(std::make_pair(_T("StartLaunch"), nomMsgFireCommand));

	// Simulation(1:start, 0:stop)
	std::function<void(std::shared_ptr<nframework::NOM>)> nomMsgSimMode;
	nomMsgSimMode = std::bind(&ScenarioManagerHandler::processSetSimulationMode, this, std::placeholders::_1);
	nomProcessorMap.insert(std::make_pair(_T("SetSimulationMode"), nomMsgSimMode));
}

void ScenarioManagerHandler::release()
{
	nomProcessorMap.clear();
}

/************************************************************************
	processMessage
************************************************************************/
void ScenarioManagerHandler::processMessage(std::shared_ptr<nframework::NOM> nomMsg)
{
	if (auto itr = nomProcessorMap.find(nomMsg->getName()); itr != nomProcessorMap.end())
		itr->second(nomMsg);
}

/************************************************************************
	Business Logic
************************************************************************/


static MLS mls;

/*
 * SetScenario 
 */
void ScenarioManagerHandler::processSetScenario(std::shared_ptr<nframework::NOM> _scenario)
{
	ntcout << _T("[") << _T(__FUNCTION__) << _T("] ") << _scenario->getName() << std::endl;
	ntcout << "recv Scenario Info in ScenarioManager!" << std::endl;

	
	mls.Launch_x = _scenario->getValue(_T("launcherX"))->toDouble();
	mls.Launch_y = _scenario->getValue(_T("launcherY"))->toDouble();
	mls.Launch_z = _scenario->getValue(_T("launcherZ"))->toDouble();
	
	mls.MissileNum = 4;

	
	mls.injectPolicy(std::unique_ptr<FirePolicy>(new SingleShotPolicy()));

	ntcout << "Launcher : X=" << mls.Launch_x
		<< " Y=" << mls.Launch_y
		<< " Z=" << mls.Launch_z << std::endl;
	ntcout << "MissileNum : " << mls.MissileNum << std::endl;
}

/*
 * StartLaunch
 */
void ScenarioManagerHandler::FireCommand(std::shared_ptr<nframework::NOM> _cmd)
{
	ntcout << _T("[") << _T(__FUNCTION__) << _T("] ") << _cmd->getName() << std::endl;
	ntcout << "Fire Command Received!" << std::endl;

	//**********GMS Fire Command
	if (mls.MissileNum > 0 && mls.canFireMode == true) {

		std::shared_ptr<NOM> missileCommandGMS = meb->getNOMInstance(userMgr->getUserName(), _T("SendGMSCommand"));
		//auto setScenarioNOM = meb->getNOMInstance(getUserName(), _T("SetScenario"));

		// Header
		missileCommandGMS->setValue(_T("msgId"), &NUShort(2002));
		missileCommandGMS->setValue(_T("length"), &NUShort(110));

		// Missile num
		missileCommandGMS->setValue(_T("fire"), &NCharacter('1'));

		//ntcout << missileCommandGMS->getValue(_T("fire"))->toChar() << std::endl;
		ntcout << _T("send Fire Command to GMS") << std::endl;

		userMgr->sendMsg(missileCommandGMS);

		mls.UpdateMissileNum();
		ntcout << "Missile Fired. Remaining: " << mls.MissileNum << std::endl;
	}
	else if (mls.canFireMode == false) {
		ntcout << "Scenario Off" << std::endl;
	}
	else {
		ntcout << "Fired Fail. We're not have Missile " << mls.MissileNum << std::endl;
	}
	

	// Plus DTO
}

void ScenarioManagerHandler::sendPeriodically() {
	int missile_num = mls.MissileNum;

	double launcher_x = mls.Launch_x;
	double launcher_y = mls.Launch_y;
	double launcher_z = mls.Launch_z;
	//1Hz 단위로 전송

	std::shared_ptr<NOM> missileState = meb->getNOMInstance(userMgr->getUserName(), _T("MissileLauncherState"));
	//auto setScenarioNOM = meb->getNOMInstance(getUserName(), _T("SetScenario"));

	// Header
	missileState->setValue(_T("msgId"), new NUShort(2001));
	missileState->setValue(_T("length"), new NUShort(32));

	// Missile num
	missileState->setValue(_T("missileCnt"), new NInteger(missile_num));
	// Launcher
	missileState->setValue(_T("launcherX"), new NDouble(launcher_x));
	missileState->setValue(_T("launcherY"), new NDouble(launcher_y));
	missileState->setValue(_T("launcherZ"), new NDouble(launcher_z));


	//ntcout << _T("send Scenario Info in CommandManager!") << std::endl;

	userMgr->sendMsg(missileState);
}

/************************************************************************
	SetSimulationMode : mode=1 start, 0 finish
************************************************************************/
void ScenarioManagerHandler::processSetSimulationMode(std::shared_ptr<nframework::NOM> _msg) {
	// msgId, length, mode를 가진다고 했으니 mode만 뽑아 쓰면 됨
	unsigned char mode = static_cast<unsigned char>(_msg->getValue(_T("mode"))->toChar());

	//ntcout << "[SetSimulationMode] mode=" << static_cast<char>(mode) << std::endl;

	if (mode == '1') {
		mls.canFireMode = 1;
		startSimulationLoop();
	}
	else {
		mls.canFireMode = 0;
		stopSimulationLoop();
	}
}

void ScenarioManagerHandler::startSimulationLoop() {

	//ntcout << "Start Scenario" << std::endl;

	nTimer = &(NTimer::getInstance());
	STDFUNCTION periodicFunc = std::bind(&ScenarioManagerHandler::sendPeriodically, this);
	timerHandle = nTimer->addPeriodicTask(500, periodicFunc);

}
void ScenarioManagerHandler::stopSimulationLoop() {
	//ntcout << "End Scenario" << std::endl;
	nTimer->removeTask(timerHandle);
}
