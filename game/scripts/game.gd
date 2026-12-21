class_name Game extends Node

enum BoardSquareState {
	ILLEGAL = 0, NONE, P1_PAWN, P2_PAWN, P1_KING, P2_KING
}

enum TurnState { WAITING, AI_TAKING_TURN,  END_TURN, SETUP };

## used to track all possible moves
enum MoveCard { INVALID = -1, TIGER, CRAB, MONKEY, CRANE, DRAGON, ELEPHANT, MANTIS, BOAR,
			 FROG, GOOSE, HORSE, EEL, RABBIT, ROOSTER, OX, COBRA};

# Preload scenes
var white_pawn_scene: PackedScene = preload("res://scenes/white_pawn.tscn");
var black_pawn_scene: PackedScene = preload("res://scenes/black_pawn.tscn");
var white_king_scene: PackedScene = preload("res://scenes/white_king.tscn");
var black_king_scene: PackedScene = preload("res://scenes/black_king.tscn");
var blank_scene: PackedScene = preload("res://scenes/blank.tscn");

var tiger_move_card_scene: PackedScene = preload("res://scenes/tiger_move_card.tscn");
var boar_move_card_scene: PackedScene = preload("res://scenes/boar_move_card.tscn");
var cobra_move_card_scene: PackedScene = preload("res://scenes/cobra_move_card.tscn");
var crab_move_card_scene: PackedScene = preload("res://scenes/crab_move_card.tscn");
var crane_move_card_scene: PackedScene = preload("res://scenes/crane_move_card.tscn");
var dragon_move_card_scene: PackedScene = preload("res://scenes/dragon_move_card.tscn");
var eel_move_card_scene: PackedScene = preload("res://scenes/eel_move_card.tscn");
var elephant_move_card_scene: PackedScene = preload("res://scenes/elephant_move_card.tscn");
var frog_move_card_scene: PackedScene = preload("res://scenes/frog_move_card.tscn");
var goose_move_card_scene: PackedScene = preload("res://scenes/goose_move_card.tscn");
var horse_move_card_scene: PackedScene = preload("res://scenes/horse_move_card.tscn");
var mantis_move_card_scene: PackedScene = preload("res://scenes/mantis_move_card.tscn");
var monkey_move_card_scene: PackedScene = preload("res://scenes/monkey_move_card.tscn");
var ox_move_card_scene: PackedScene = preload("res://scenes/ox_move_card.tscn");
var rabbit_move_card_scene: PackedScene = preload("res://scenes/rabbit_move_card.tscn");
var rooster_move_card_scene: PackedScene = preload("res://scenes/rooster_move_card.tscn");

const ai_marker = BoardSquareState.P2_KING;
const player_marker = BoardSquareState.P1_KING;

@export var piece_grid_container: GridContainer;
@onready var player_one_moves =  $"../PlayerOneCards"
@onready var player_two_moves = $"../PlayerTwoCards"
@onready var extra_move_card = $"../ExtraMoveCardContainer"
@onready var simulation_status_label = $"../VFlowContainer/SimulationStatus"
@onready var trials_spinbox = $"../VFlowContainer/TrialsSpinbox"
@onready var exploration_constant_spinbox = $"../VFlowContainer/ECSpinbox"
@onready var iterations_spinbox = $"../VFlowContainer/IterationsSpinbox"
@onready var turn_timer_spinbox = $"../VFlowContainer/TurnTimerSpinbox"
@onready var sufficienty_threshold_spinbox = $"../VFlowContainer/SufficiencyThresholdSpinbox"
@onready var start_button = $"../VFlowContainer/StartButton"
@onready var st_toggle_button = $"../VFlowContainer/STEnalbled"
@onready var heuristic_toggle_button = $"../VFlowContainer/HeuristicEnabled"
@onready var logging_toggle_button = $"../VFlowContainer/LoggingEnabled"

var game_controller: GameController;
var logger: OnitamaLogger;
var turn_state: TurnState;
var take_next_turn: bool = true;
var turn_delay;
var start_time;
var trials = 0;
var exploration_constant;
var sufficiency_threshold;
var max_iterations;
var trial_count = 0
var ai_wins = 0;
var random_wins = 0;
var st_enabled = false;
var heuristic_enabled = false;
var logging_enabled = false;
var is_experiment_running = false
var experiment_number = 0;

# Called when the node enters the scene tree for the first time.
func _ready() -> void:
	simulation_status_label.text = print_simulation_status()
	turn_delay = turn_timer_spinbox.value
	trials = trials_spinbox.value
	exploration_constant = exploration_constant_spinbox.value
	sufficiency_threshold = sufficienty_threshold_spinbox.value
	max_iterations = iterations_spinbox.value
	initGame()
	simulation_status_label.text = print_simulation_status()
	
	logger = OnitamaLogger.new()

# Called every frame. 'delta' is the elapsed time since the previous frame.
func _process(delta: float) -> void:
	if (is_experiment_running):
		turn_state = game_controller.getTurnState()
		
		if turn_state == TurnState.SETUP:
			var end_time = Time.get_unix_time_from_system()
			if end_time - start_time < turn_delay:
				return
			game_controller.startGame()
			
		turn_state = game_controller.getTurnState()
		if game_controller.isGameRunning():
			## Add a small delay to allow actions to be seen
			if turn_state == TurnState.WAITING:
				game_controller.handleMousePress()
			elif turn_state == TurnState.END_TURN:
				var end_time = Time.get_unix_time_from_system()
				if end_time - start_time < turn_delay:
					return
				game_controller.nextTurn()
				if game_controller.getTurnMarker() == ai_marker:
					start_time = Time.get_unix_time_from_system()
				render_board()
				start_time = Time.get_unix_time_from_system()
			elif turn_state == TurnState.AI_TAKING_TURN:
				game_controller.aiTurn()
		elif (trial_count >= trials):
			# experiment is complete, reset
			simulation_status_label.text = print_simulation_status()
			is_experiment_running = false
			toggle_ui_enabled()
			experiment_number += 1
		elif (game_controller.getWinner() == BoardSquareState.P1_KING):
			random_wins += 1
			if (logging_enabled):
				if (trial_count == 0):
					logger.logResultsHeader(experiment_number)
				logger.logResultsData(experiment_number, trial_count, false);
			trial_count += 1
			game_controller.resetBlackboard()
			if (trial_count < trials):
				initGame()
			simulation_status_label.text = print_simulation_status()
		elif (game_controller.getWinner() == BoardSquareState.P2_KING):
			ai_wins += 1
			if (logging_enabled):
				if (trial_count == 0):
					logger.logResultsHeader(experiment_number)
				logger.logResultsData(experiment_number, trial_count, true);
			trial_count += 1
			game_controller.resetBlackboard()
			if (trial_count < trials):
				initGame()
			simulation_status_label.text = print_simulation_status()

func _input(event: InputEvent) -> void:
	#TODO Allow human input
	pass

func initGame():
	game_controller = GameController.new();
	game_controller.init(max_iterations, exploration_constant, sufficiency_threshold, heuristic_enabled, st_enabled);
	render_board()
	game_controller.setupGame();
	turn_state = game_controller.getTurnState()
	start_time = Time.get_unix_time_from_system()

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

func print_simulation_status() -> String:
	return """
	Trial #: %d
	AI Wins: %d / %d
	""" % [trial_count, ai_wins, trials]

func resetExperiment() ->void:
	if (trial_count >= trials and !game_controller.isGameRunning() and !is_experiment_running):
		turn_delay = turn_timer_spinbox.value
		trials = trials_spinbox.value
		exploration_constant = exploration_constant_spinbox.value
		sufficiency_threshold = sufficienty_threshold_spinbox.value
		max_iterations = iterations_spinbox.value
		ai_wins = 0
		random_wins = 0
		trial_count = 0
		initGame()
		simulation_status_label.text = print_simulation_status()

func clear():
	for child in piece_grid_container.get_children():
		piece_grid_container.remove_child(child)
		
	for child in player_one_moves.get_children():
		player_one_moves.remove_child(child)
	
	for child in player_two_moves.get_children():
		player_two_moves.remove_child(child)
	
	for child in extra_move_card.get_children():
		extra_move_card.remove_child(child)

func get_move_card(move_card_id) -> PackedScene:
	match move_card_id:
		MoveCard.TIGER:
			return tiger_move_card_scene
		MoveCard.CRAB:
			return crab_move_card_scene
		MoveCard.MONKEY:
			return monkey_move_card_scene
		MoveCard.CRANE:
			return crane_move_card_scene
		MoveCard.DRAGON:
			return dragon_move_card_scene
		MoveCard.ELEPHANT:
			return elephant_move_card_scene
		MoveCard.MANTIS:
			return mantis_move_card_scene
		MoveCard.BOAR:
			return boar_move_card_scene
		MoveCard.FROG:
			return frog_move_card_scene
		MoveCard.GOOSE:
			return goose_move_card_scene
		MoveCard.HORSE:
			return horse_move_card_scene
		MoveCard.EEL:
			return eel_move_card_scene
		MoveCard.RABBIT:
			return rabbit_move_card_scene
		MoveCard.ROOSTER:
			return rooster_move_card_scene
		MoveCard.OX:
			return ox_move_card_scene
		MoveCard.COBRA:
			return cobra_move_card_scene
		_:
			return tiger_move_card_scene

func diagonal_reflection(move_card_scene: Node):
	var parent = move_card_scene.find_child("MarginContainer")
	var moves = parent.find_child("AvailableMoves")
	parent.remove_child(moves)
	moves.owner = null
	# reflection
	var grid_container_cast: GridContainer = moves as GridContainer
	grid_container_cast.offset_transform_enabled = true;
	grid_container_cast.offset_transform_scale = Vector2(-1, -1);
	parent.add_child(grid_container_cast)
	return move_card_scene;

func render_board():
	clear()
	for state in game_controller.getBoardState():
		match state:
			BoardSquareState.NONE:
				piece_grid_container.add_child(blank_scene.instantiate())
			BoardSquareState.P1_PAWN:
				piece_grid_container.add_child(white_pawn_scene.instantiate())
			BoardSquareState.P1_KING:
				piece_grid_container.add_child(white_king_scene.instantiate())
			BoardSquareState.P2_PAWN:
				piece_grid_container.add_child(black_pawn_scene.instantiate())
			BoardSquareState.P2_KING:
				piece_grid_container.add_child(black_king_scene.instantiate())
			_:
				piece_grid_container.add_child(blank_scene.instantiate())
	
	for card in game_controller.getPlayerOneMoves():
		player_one_moves.add_child(diagonal_reflection(get_move_card(card).instantiate()))
	
	for card in game_controller.getPlayerTwoMoves():
		player_two_moves.add_child(get_move_card(card).instantiate())
	
	extra_move_card.add_child(get_move_card(game_controller.getExtraMoveCard()).instantiate())

func _on_start_button_pressed() -> void:
	resetExperiment();
	is_experiment_running = true;
	toggle_ui_enabled()

func toggle_ui_enabled():
	start_button.disabled = !start_button.disabled;
	st_toggle_button.disabled = !st_toggle_button.disabled;
	heuristic_toggle_button.disabled = !heuristic_toggle_button.disabled;
	logging_toggle_button.disabled = !logging_toggle_button.disabled;
	exploration_constant_spinbox.editable = !exploration_constant_spinbox.editable;
	sufficienty_threshold_spinbox.editable = !sufficienty_threshold_spinbox.editable;
	iterations_spinbox.editable = !iterations_spinbox.editable;

func _on_turn_timer_spinbox_value_changed(value: float) -> void:
	turn_delay = value

func _on_trials_spinbox_value_changed(value: float) -> void:
	if (!is_experiment_running):
		trial_count = 0
		ai_wins = 0
		trials = value
		simulation_status_label.text = print_simulation_status()

func _on_st_enalbled_toggled(toggled_on: bool) -> void:
	st_enabled = toggled_on
	if (!game_controller.isGameRunning()):
		initGame()

func _on_heuristic_enabled_toggled(toggled_on: bool) -> void:
	heuristic_enabled = toggled_on
	if (!game_controller.isGameRunning()):
		initGame()

func _on_logging_enabled_toggled(toggled_on: bool) -> void:
	logging_enabled = toggled_on;
