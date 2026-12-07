
extends Node2D

@export var camera_bounds: ReferenceRect

func _ready() -> void:
  # Ждем один кадр, чтобы C++ классы и активная камера точно инициализировались
	await get_tree().process_frame
  
  # Берем текущую активную 2D-камеру сцены независимо от её имени
	var cam: Camera2D = get_viewport().get_camera_2d()
  
	if cam and camera_bounds:
		var rect: Rect2 = camera_bounds.get_global_rect()

		cam.limit_left = int(rect.position.x)
		cam.limit_top = int(rect.position.y)
		cam.limit_right = int(rect.end.x)
		cam.limit_bottom = int(rect.end.y)
		cam.limit_smoothed = true

		camera_bounds.hide() # Прячем красную рамку в игре
		print("Успех! Лимиты установлены для камеры: ", cam.name)
	else:
		print("Активная Camera2D не найдена!")
