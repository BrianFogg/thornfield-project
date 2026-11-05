#pragma once

class Camera {
private:
    int tile_x = 0;
    int tile_y = 0;

    int visible_width;
    int visible_height;

public:
    Camera(int visible_width, int visible_height);

    int GetTileX() const {return tile_x;}
    int GetTileY() const {return tile_y;}
    int GetVisibleWidth() const {return visible_width;}
    int GetVisibleHeight() const {return visible_height;}

    void SetPosition(int tile_x, int tile_y, int world_width, int world_height);

    void SetVisibleSize(int width, int height);
};