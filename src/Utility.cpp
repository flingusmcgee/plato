#include "Utility.h"

/* Get the coordinates of the top-left corner required for `SDL_Render`. Inverse of `getPhysicsAnchor` */
SDL_FRect getRenderAnchor(SDL_FRect rect) {
    return { rect.x - rect.w / 2, rect.y - rect.h, rect.w, rect.h };
}

/* Get the coordinates of the bottom-middle required for physics. Inverse of `getRenderAnchor` */
SDL_FRect getPhysicsAnchor(SDL_FRect rect) {
    return { rect.x + rect.w / 2, rect.y + rect.h, rect.w, rect.h };
}

/* Translates a rect's x and y coordinates */
SDL_FRect translate(SDL_FRect rect, Vector offset) {
    return { rect.x + offset.x, rect.y + offset.y, rect.w, rect.h };
}

/* Converts an angle and magnitude into a translatable offset value */
Vector getVector(float angle, float magnitude) {
    return { SDL_cosf(angle) * magnitude, SDL_sinf(angle) * magnitude };
}

/* Computes the distance or magnitude of a vector */
float getDistance(Vector vector) {
    return SDL_sqrtf(vector.x * vector.x + vector.y * vector.y);
}

/* Computes the angle of a vector, with `0` being right and `PI/2` being down */
float getDirection(Vector vector) {
    return SDL_atan2f(vector.y, vector.x);
}

/* Returns a proportional vector with a magnitude of `1` */
Vector normalize(Vector vector) {
    return vector / getDistance(vector);
}

/* Determines collision between AABB `SDL_FRect` */
bool isColliding(SDL_FRect box1, SDL_FRect box2) {
    const float BOX1TOP = box1.y;
    const float BOX1BOTTOM = box1.y + box1.h;
    const float BOX1LEFT = box1.x;
    const float BOX1RIGHT = box1.x + box1.w;
    const float BOX2TOP = box2.y;
    const float BOX2BOTTOM = box2.y + box2.h;
    const float BOX2LEFT = box2.x;
    const float BOX2RIGHT = box2.x + box2.w;

    return BOX1TOP < BOX2BOTTOM && BOX1BOTTOM > BOX2TOP && BOX1RIGHT > BOX2LEFT && BOX1LEFT < BOX2RIGHT;
}

/* Determines if a point lies within an `SDL_FRect` */
bool isContained(Vector point, SDL_FRect box) {
    const float POINTY = point.y;
    const float POINTX = point.x;
    const float BOXTOP = box.y;
    const float BOXBOTTOM = box.y + box.h;
    const float BOXLEFT = box.x;
    const float BOXRIGHT = box.x + box.w;

    return POINTY < BOXBOTTOM && POINTY > BOXTOP && POINTX > BOXLEFT && POINTX < BOXRIGHT;
}
