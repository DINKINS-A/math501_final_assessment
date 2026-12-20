#include "ai_actor_onitama.h"
#include "ai_brain_onitama.h"
#include "game_controller.h"
#include <iostream>

AIActor_Onitama::AIActor_Onitama() {
    gameController = nullptr;
}

AIActor_Onitama::~AIActor_Onitama() {

}

// AIActorBase overrides
bool AIActor_Onitama::Init(std::string _id, AIConstructorBase& _constructor) {
    actorID = _id;

	// create new brain
	brain =  std::make_unique<AIBrain_Onitama>();

	brain->Init(_constructor, *this);



	return true;
}

/*
* SetGameContext will set the game controller context
*
 - AI decision making data should be on the blackboard, not accessed via the game controller

*/
void AIActor_Onitama::SetGameContext(GameController& _gameController) {
    gameController = &_gameController;
}

//  ** Game Loop **


/*
* Update will cause the AI Actor to use the brain to make a decision
*/
void AIActor_Onitama::Update(float _dt) {
    brain->Update();
}

//Unused
void AIActor_Onitama::PreTransition() {

}

void AIActor_Onitama::MakeMove(std::pair<int, int> _start, std::pair<int, int> _end, int move) {
    if (gameController == nullptr)
	{
		std::cout << "ERROR - gameController in AIActor_Onitama is null" << std::endl;
	}
	else
	{
		gameController->makeMove(_start.first, _start.second, _end.first, _end.second, move);
	}
}

void AIActor_Onitama::Pass() {
	    if (gameController == nullptr)
	{
		std::cout << "ERROR - gameController in AIActor_Onitama is null" << std::endl;
	}
	else
	{
		gameController->pass();
	}
}