class_name Game extends Node

enum BOARD_SQUARE_STATE {
	ILLEGAL = -1, NONE = 0, P1_PAWN = 1, P2_PAWN = 2, P1_KING = 3, P2_KING = 4
}

var game_controller: GameController;

# Called when the node enters the scene tree for the first time.
func _ready() -> void:
	game_controller = GameController.new();
	game_controller.init();
	game_controller.setupGame();


# Called every frame. 'delta' is the elapsed time since the previous frame.
func _process(delta: float) -> void:
	game_controller.update(delta);
	if game_controller.isGameRunning():
		game_controller.handleMousePress()
		_print_board()

func _print_board() -> void:
	print("[")
	var count = 0
	for state in game_controller.getBoardState():
		if count == 4:
			count = 0
			print(BOARD_SQUARE_STATE.keys()[state])
			continue
		printraw(BOARD_SQUARE_STATE.keys()[state] + ", ")
		count+=1
	print("\n]\n\n")
