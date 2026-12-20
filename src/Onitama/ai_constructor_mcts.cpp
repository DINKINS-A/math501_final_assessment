#include "ai_constructor_mcts.h"
#include "ai_actor_onitama.h"

bool AIConstructor_MCTS::Init() {

	method = AIConstructorBase::Method::MCTS;
	return true;
}



/*
DefineActions creates all the possible actions that the AI can perform
*/
void AIConstructor_MCTS::DefineActions()
{



	//Define the function for making a move
	auto makeMoveFunction = [](AIBrainBlackboardBase& bb) -> ActionStatus {
		AIActor_Onitama* actor = static_cast<AIActor_Onitama*>(bb.GetActorContext());

		std::pair<int, int> _start = actor->GetBBValue<std::pair<int, int>>("StartCoord");
		std::pair<int, int> _end = actor->GetBBValue<std::pair<int, int>>("EndCoord");
		int _move = actor->GetBBValue<int>("SelectedMove");
		
		// if move is valid
		if (_move != -1)
			actor->MakeMove(_start, _end, _move);
		else
			actor->Pass();

		return ActionStatus::ACTION_SUCCESS;
	};


	// Link the function to an identifier
	AddActionByName("ActionMakeMove", makeMoveFunction);


}

/*
   DefineConsiderations creates all Considerations that will be linked to Options
// Options will only be selected if the Condition is true
*/
void AIConstructor_MCTS::DefineConsiderations()
{


}


/*
* DefineOptions links the Options with Considerations and Actions
*/
void AIConstructor_MCTS::DefineOptions()
{

	// Single Option for OniAIActor_Onitama
	AddOptionByName("MakeMove", "ActionMakeMove");

}




