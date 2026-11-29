class_name Game extends Node

enum BoardSquareState {
	ILLEGAL = 0, NONE, P1_PAWN, P2_PAWN, P1_KING, P2_KING
}

enum TurnState { WAITING, AI_TAKING_TURN,  END_TURN, SETUP };

var white_pawn_scene: PackedScene = preload("res://scenes/white_pawn.tscn");
var black_pawn_scene: PackedScene = preload("res://scenes/black_pawn.tscn");
var white_queen_scene: PackedScene = preload("res://scenes/white_queen.tscn");
var black_queen_scene: PackedScene = preload("res://scenes/black_queen.tscn");
var blank_scene: PackedScene = preload("res://scenes/blank.tscn");

const ai_marker = BoardSquareState.P2_KING;
const player_marker = BoardSquareState.P1_KING;

@export var piece_grid_container: GridContainer;

var game_controller: GameController;
var turn_state: TurnState;
var take_next_turn: bool = true;
var turn_delay = 2.5
var start_time;

# Called when the node enters the scene tree for the first time.
func _ready() -> void:
	game_controller = GameController.new();
	game_controller.init();
	game_controller.setupGame();
	turn_state = game_controller.getTurnState()
	start_time = Time.get_unix_time_from_system()


# Called every frame. 'delta' is the elapsed time since the previous frame.
func _process(delta: float) -> void:
	turn_state = game_controller.getTurnState()
	if turn_state == TurnState.SETUP:
		var end_time = Time.get_unix_time_from_system()
		if end_time - start_time < turn_delay:
			return
		game_controller.startGame()
		

	if game_controller.isGameRunning():
		## Add a small delay to allow actions to be seen
		if turn_state == TurnState.END_TURN:
			var end_time = Time.get_unix_time_from_system()
			if end_time - start_time < turn_delay:
				return
			game_controller.nextTurn()
			if game_controller.getTurnMarker() == ai_marker:
				start_time = Time.get_unix_time_from_system()
			render_board()
			start_time = Time.get_unix_time_from_system()
		elif turn_state == TurnState.AI_TAKING_TURN:
			var end_time = Time.get_unix_time_from_system()
			if end_time - start_time < turn_delay:
				return
			game_controller.aiTurn()
			print("\nAI THINKING...\n")
			start_time = Time.get_unix_time_from_system()
			

func _input(event: InputEvent) -> void:
	if event is InputEventMouseButton:
		var cast_event := event as InputEventMouseButton
		if not cast_event.pressed:
			print("\nHUMAN MOVE...\n")
			game_controller.handleMousePress()

func print_board() -> void:
	print("[")
	var count = 0
	for state in game_controller.getBoardState():
		if count == 4:
			count = 0
			print(BoardSquareState.keys()[state])
			continue
		printraw(BoardSquareState.keys()[state] + ", ")
		count+=1
	print("\n]\n\n")

func clear_grid():
	for child in piece_grid_container.get_children():
		piece_grid_container.remove_child(child)

func render_board():
	clear_grid()
	for state in game_controller.getBoardState():
		match state:
			BoardSquareState.NONE:
				piece_grid_container.add_child(blank_scene.instantiate())
			BoardSquareState.P1_PAWN:
				piece_grid_container.add_child(white_pawn_scene.instantiate())
			BoardSquareState.P1_KING:
				piece_grid_container.add_child(white_queen_scene.instantiate())
			BoardSquareState.P2_PAWN:
				piece_grid_container.add_child(black_pawn_scene.instantiate())
			BoardSquareState.P2_KING:
				piece_grid_container.add_child(black_queen_scene.instantiate())
			_:
				piece_grid_container.add_child(blank_scene.instantiate())
