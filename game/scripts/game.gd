class_name Game extends Node

var game_controller: GameController;

# Called when the node enters the scene tree for the first time.
func _ready() -> void:
	game_controller = GameController.new();
	game_controller.init();
	game_controller.setupGame();


# Called every frame. 'delta' is the elapsed time since the previous frame.
func _process(delta: float) -> void:
	var result: int = game_controller.update(delta);
	print(result)
	if (result == 0):
		game_controller.handleMousePress()
