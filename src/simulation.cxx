#include "simulation.h"
#include "constants.h"
#include <format>

Simulation::Simulation()
{
    started = false;
    elasticButton = Button();
    elasticButton.setPosition(ELASTIC_BUTTON_POSITION);
    inelasticButton = Button();
    inelasticButton.setPosition(INELASTIC_BUTTON_POSITION);
    fiveKgButton = Button();
    fiveKgButton.setPosition(FIVEKG_BUTTON_POSITION);
    tenKgButton = Button();
    tenKgButton.setPosition(TENKG_BUTTON_POSITION);
    twentyKgButton = Button();
    twentyKgButton.setPosition(TWENTYKG_BUTTON_POSITION);
    
    ball1.setColor(PINK);
    ball2.setColor(ORANGE);

    setInitialValues();
    

    startButton = Button();
    startButton.setPosition(START_BUTTON_POSITION);
    stopButton = Button();
    stopButton.setPosition(STOP_BUTTON_POSITION);
    resetButton = Button();
    resetButton.setPosition(RESET_BUTTON_POSITION);

    startButton.setColor(GREEN);
    stopButton.setColor(RED);
    resetButton.setColor(YELLOW);
}

void Simulation::setInitialValues() {
    elasticButton.setClicked(true);
    fiveKgButton.setClicked(true);
    inelasticButton.setClicked(false);
    tenKgButton.setClicked(false);
    twentyKgButton.setClicked(false);
    isElastic = true;

    ball1.setMass(5.0f);
    ball2.setMass(10.0f);
    ball1.setRadius(5.0f * 4);
    ball2.setRadius(10.0f * 4);
    ball1.setPosition(Vector2{(float)SPACING + 40, (float)HEIGHT / 2});
    ball2.setPosition(Vector2{(float)WIDTH - SPACING - 40, (float)HEIGHT / 2}); 
    ball1.setVelocity(20.0f, 0.0f);
    ball2.setVelocity(-20.0f, 0.0f);
}

void Simulation::drawSimulation()
{
    drawScreen();
    drawObjects();
}

void Simulation::drawScreen()
{
    ClearBackground(SKYBLUE);
}

void Simulation::drawObjects()
{
    // DrawCircleV(Vector2{100, 100}, RADIO_BUTTON_RADIUS, RED);
    elasticButton.drawSelf();
    inelasticButton.drawSelf();
    fiveKgButton.drawSelf();
    tenKgButton.drawSelf();
    twentyKgButton.drawSelf();
    DrawText("Elastic", ELASTIC_BUTTON_POSITION.x - SPACING / 2, ELASTIC_BUTTON_POSITION.y - 50, FONT_SIZE, BLACK);
    DrawText("Inlastic", INELASTIC_BUTTON_POSITION.x - SPACING / 2, INELASTIC_BUTTON_POSITION.y - 50, FONT_SIZE, BLACK);
    DrawText("Mass", TENKG_BUTTON_POSITION.x - SPACING / 2, TENKG_BUTTON_POSITION.y - 80, FONT_SIZE, BLACK);
    DrawText("5kg", FIVEKG_BUTTON_POSITION.x - SPACING / 2, FIVEKG_BUTTON_POSITION.y - 50, FONT_SIZE, BLACK);
    DrawText("10kg", TENKG_BUTTON_POSITION.x - SPACING / 2, TENKG_BUTTON_POSITION.y - 50, FONT_SIZE, BLACK);
    DrawText("20kg", TWENTYKG_BUTTON_POSITION.x - SPACING / 2, TWENTYKG_BUTTON_POSITION.y - 50, FONT_SIZE, BLACK);
    DrawText(std::format("Mass 1: {}kg", ball1.getMass()).c_str(), SPACING, SPACING, FONT_SIZE, BLACK);
    DrawText(std::format("Velocity 1: {}m/s", ball1.getVelocity().x).c_str(), SPACING, SPACING * 2, FONT_SIZE, BLACK);
    DrawText(std::format("Mass 2: {}kg", ball2.getMass()).c_str(), WIDTH - SPACING * 7, SPACING, FONT_SIZE, BLACK);
    DrawText(std::format("Velocity 2: {}m/s", ball2.getVelocity().x).c_str(), WIDTH - SPACING * 7, SPACING * 2, FONT_SIZE, BLACK);
    DrawText(std::format("Kinetic Energy 1: {:.4f} J", ball1.getKineticEnergy()).c_str(), SPACING, SPACING * 4, FONT_SIZE, BLACK);
    DrawText(std::format("Kinetic Energy 2: {:.4f} J", ball2.getKineticEnergy()).c_str(), WIDTH - SPACING * 7, SPACING * 4, FONT_SIZE, BLACK);
    ball1.drawSelf();
    ball2.drawSelf();
    DrawText("Start/Continue", START_LABEL_POSITION.x, START_LABEL_POSITION.y, FONT_SIZE, BLACK);
    DrawText("Pause", STOP_LABEL_POSITION.x, STOP_LABEL_POSITION.y, FONT_SIZE, BLACK);
    DrawText("Reset", RESET_LABEL_POSITION.x, RESET_LABEL_POSITION.y, FONT_SIZE, BLACK);
    startButton.drawSelf();
    stopButton.drawSelf();
    resetButton.drawSelf();

    // DrawText(std::format("delta_t : {:.4f} s", GetFrameTime()).c_str(), STOP_LABEL_POSITION.x, STOP_LABEL_POSITION.y + SPACING * 2, 20, BLACK);
}

void Simulation::updatePositions()
{
    if(started) {
        Vector2 firstPosition = ball1.getPosition();
        Vector2 secondPosition = ball2.getPosition();
        firstPosition.x += ball1.getVelocity().x * GetFrameTime() * SCALE; // GetFrameTime() == delta t
        secondPosition.x += ball2.getVelocity().x * GetFrameTime() * SCALE; 
      
        bool leftWallB1 = CheckCollisionCircleLine(firstPosition, ball1.getRadius(), TOP_LEFT_CORNER, BOTTOM_LEFT_CORNER);
        bool rightWallB1 = CheckCollisionCircleLine(firstPosition, ball1.getRadius(), TOP_RIGHT_CORNER, BOTTOM_RIGHT_CORNER);
        bool leftWallB2 = CheckCollisionCircleLine(secondPosition, ball2.getRadius(), TOP_LEFT_CORNER, BOTTOM_LEFT_CORNER);
        bool rightWallB2 = CheckCollisionCircleLine(secondPosition, ball2.getRadius(), TOP_RIGHT_CORNER, BOTTOM_RIGHT_CORNER);
        bool objectsCollide = CheckCollisionCircles(firstPosition, ball1.getRadius(), secondPosition, ball2.getRadius());
        if(objectsCollide) {
            // An elastic or inelastic collision
            float mass1 = ball1.getMass();
            float mass2 = ball2.getMass();
            float velocity2 = (2.0f * mass1 * ball1.getVelocity().x - mass1 * ball2.getVelocity().x + mass2 * ball2.getVelocity().x) / (mass1 + mass2);
            float velocity1 = ball2.getVelocity().x + velocity2 - ball1.getVelocity().x;
            if(isElastic) {
                ball1.setVelocity(velocity1, 0.0f);
                ball2.setVelocity(velocity2, 0.0f);
            } else { // if it is inelastic, we lose 2% of total kinetic energy due to external force
                ball1.setVelocity(velocity1 * sqrt(0.98f), 0.0f);
                ball2.setVelocity(velocity2 * sqrt(0.98f), 0.0f);
            }
            ball1.setPosition(firstPosition);
            ball2.setPosition(firstPosition.x + ball1.getRadius() + ball2.getRadius(), firstPosition.y);
        }  else {
                ball1.setPosition(firstPosition);
                ball2.setPosition(secondPosition);
        }
        if(leftWallB1 || rightWallB1) {
            if (isElastic) {
                ball1.setVelocity(ball1.getVelocity().x * -1.0f, 0.0f);
            } else {
                ball1.setVelocity(ball1.getVelocity().x * sqrt(0.98) * -1.0f, 0.0f); // lose 2% for the collision on the wall
            }

            if(leftWallB1) {
                ball1.setPosition(ball1.getRadius(), (float)HEIGHT / 2);
            } else {
                ball1.setPosition(WIDTH - ball1.getRadius(), (float)HEIGHT / 2);
            }
        } 
        if(leftWallB2 || rightWallB2) {
            if (isElastic) {
                ball2.setVelocity(ball2.getVelocity().x * -1.0f, 0.0f);
            } else {
                ball2.setVelocity(ball2.getVelocity().x * sqrt(0.98) * -1.0f, 0.0f); // lose 2% for the collision on the wall
            }

            if(leftWallB2) {
                ball2.setPosition(ball2.getRadius(), (float)HEIGHT / 2);
            } else {
                ball2.setPosition(WIDTH - ball2.getRadius(), (float)HEIGHT / 2);
            }
        }
    }
}

void Simulation::getInput()
{
    Vector2 mousePosition = GetMousePosition();
    SetMouseCursor(MOUSE_CURSOR_DEFAULT);

    if (CheckCollisionPointCircle(mousePosition, elasticButton.getPosition(), RADIO_BUTTON_RADIUS)) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            elasticButton.setClicked(true);
            inelasticButton.setClicked(false);
            isElastic = true;
        }
    }

    if (CheckCollisionPointCircle(mousePosition, inelasticButton.getPosition(), RADIO_BUTTON_RADIUS)) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            elasticButton.setClicked(false);
            inelasticButton.setClicked(true);
            isElastic = false;
        }
    }

    if (CheckCollisionPointCircle(mousePosition, fiveKgButton.getPosition(), RADIO_BUTTON_RADIUS)) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            fiveKgButton.setClicked(true);
            tenKgButton.setClicked(false);
            twentyKgButton.setClicked(false);
            ball1.setMass(5.0f);
            ball1.setRadius(5.0f * 4);
        }
    }

    if (CheckCollisionPointCircle(mousePosition, tenKgButton.getPosition(), RADIO_BUTTON_RADIUS)) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            fiveKgButton.setClicked(false);
            tenKgButton.setClicked(true);
            twentyKgButton.setClicked(false);
            ball1.setMass(10.0f);
            ball1.setRadius(10.0f * 4);
        }
    }

    if (CheckCollisionPointCircle(mousePosition, twentyKgButton.getPosition(), RADIO_BUTTON_RADIUS)) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            fiveKgButton.setClicked(false);
            tenKgButton.setClicked(false);
            twentyKgButton.setClicked(true);
            ball1.setMass(20.0f);
            ball1.setRadius(20.0f * 4);
        }
    }

    if (CheckCollisionPointCircle(mousePosition, startButton.getPosition(), RADIO_BUTTON_RADIUS)) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            started = true;
        }
    }

    if (CheckCollisionPointCircle(mousePosition, stopButton.getPosition(), RADIO_BUTTON_RADIUS)) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            started = false;
        }
    }

    if (CheckCollisionPointCircle(mousePosition, resetButton.getPosition(), RADIO_BUTTON_RADIUS)) {
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            started = false;
            setInitialValues();
        }
    }
}
