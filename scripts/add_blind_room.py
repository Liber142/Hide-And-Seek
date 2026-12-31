import copy
import sys
import numpy as np
import twmap

ROOM_W = 80
ROOM_H = 60
MARGIN_TOP = 20
BLIND_TILE_ID = 147


def add_blind_room(input_path: str, output_path: str):
    m = twmap.Map(input_path)
    game = m.game_layer()
    old_h, old_w, _ = game.tiles.shape

    if m.front_layer() is not None and np.any(m.front_layer().tiles[..., 0] == BLIND_TILE_ID):
        print(f"Тайл {BLIND_TILE_ID} уже присутствует на карте {input_path}")
        return

    new_w = max(old_w, ROOM_W + 20)
    new_h = old_h + MARGIN_TOP + ROOM_H + 10

    room_x0 = (new_w - ROOM_W) // 2
    room_y0 = old_h + MARGIN_TOP
    room_x1 = room_x0 + ROOM_W - 1
    room_y1 = room_y0 + ROOM_H - 1

    center_x = room_x0 + ROOM_W // 2
    center_y = room_y0 + ROOM_H // 2

    # Расширяем все тайловые слои (проверяем наличие .tiles вместо isinstance)
    for group in m.groups:
        for layer in group.layers:
            if hasattr(layer, "tiles") and layer.tiles is not None:
                h, w, c = layer.tiles.shape
                new_tiles = np.zeros((new_h, new_w, c), dtype=layer.tiles.dtype)
                new_tiles[:h, :w] = layer.tiles
                layer.tiles = new_tiles

    # Строим закрытую коробку в GameLayer
    g_tiles = m.game_layer().tiles
    g_tiles[room_y0:room_y1 + 1, room_x0, 0] = 1
    g_tiles[room_y0:room_y1 + 1, room_x1, 0] = 1
    g_tiles[room_y0, room_x0:room_x1 + 1, 0] = 1
    g_tiles[room_y1, room_x0:room_x1 + 1, 0] = 1

    # Получаем FrontLayer или создаем его через доступный метод twmap
    front = m.front_layer()
    if front is None:
        if hasattr(m, "add_front_layer"):
            m.add_front_layer()
            front = m.front_layer()
        else:
            # Находим группу с GameLayer и добавляем туда FrontLayer
            for group in m.groups:
                if any(l == game for l in group.layers):
                    if hasattr(group, "add_front_layer"):
                        group.add_front_layer()
                    else:
                        new_front = copy.deepcopy(game)
                        new_front.tiles = np.zeros_like(game.tiles)
                        if hasattr(new_front, "name"):
                            new_front.name = "Front"
                        group.layers.append(new_front)
                    break
            front = m.front_layer()

    if front is None:
        raise RuntimeError(
            f"Не удалось создать FrontLayer. Доступные методы Map: {[x for x in dir(m) if 'front' in x.lower() or 'layer' in x.lower()]}"
        )

    front.tiles[center_y, center_x, 0] = BLIND_TILE_ID

    m.save(output_path)
    print(f"Готово: {output_path} (центр комнаты: X={center_x}, Y={center_y})")


if __name__ == "__main__":
    if len(sys.argv) < 3:
        print("Использование: python add_blind_room.py input.map output.map")
        sys.exit(1)
    add_blind_room(sys.argv[1], sys.argv[2])

