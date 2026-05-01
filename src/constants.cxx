#include "constants.h"
extern constexpr int WIDTH = 1280;
extern constexpr int HEIGHT = WIDTH / 16 * 9;

extern constexpr int RADIO_BUTTON_RADIUS = 20;
extern constexpr int SPACING = 50;
extern constexpr Vector2 ELASTIC_BUTTON_POSITION = Vector2{SPACING, HEIGHT - 50};
extern constexpr Vector2 INELASTIC_BUTTON_POSITION = Vector2{SPACING * 4, HEIGHT - 50};
extern constexpr Vector2 MASS_LABEL_POSITION = Vector2{SPACING * 8, HEIGHT - 50};
extern constexpr Vector2 FIVEKG_BUTTON_POSITION = Vector2{SPACING * 10, HEIGHT - 50};
extern constexpr Vector2 TENKG_BUTTON_POSITION = Vector2{SPACING * 12, HEIGHT - 50};
extern constexpr Vector2 TWENTYKG_BUTTON_POSITION = Vector2{SPACING * 14, HEIGHT - 50};
extern constexpr Vector2 START_BUTTON_POSITION = Vector2{(WIDTH/2) - (SPACING * 2), SPACING * 2};
extern constexpr Vector2 STOP_BUTTON_POSITION = Vector2{(WIDTH/2), SPACING * 2};
extern constexpr Vector2 RESET_BUTTON_POSITION = Vector2{(WIDTH/2) + (SPACING * 2), SPACING * 2};
extern constexpr Vector2 START_LABEL_POSITION = Vector2{(WIDTH/2) - (SPACING * 4.5), SPACING};
extern constexpr Vector2 STOP_LABEL_POSITION = Vector2{(WIDTH/2) - SPACING / 2, SPACING};
extern constexpr Vector2 RESET_LABEL_POSITION = Vector2{(WIDTH/2) + (SPACING * 1.5), SPACING};
extern constexpr int SCALE = 15;
extern constexpr Vector2 TOP_LEFT_CORNER = Vector2{0.0f, 0.0f};
extern constexpr Vector2 BOTTOM_LEFT_CORNER = Vector2{0.0f, HEIGHT};
extern constexpr Vector2 TOP_RIGHT_CORNER = Vector2{WIDTH, 0.0f};
extern constexpr Vector2 BOTTOM_RIGHT_CORNER = Vector2{WIDTH, HEIGHT};
extern constexpr int FONT_SIZE = 20;