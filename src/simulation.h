#pragma once
#include "raylib.h"
#include "ball.h"
#include "button.h"

// Singleton class to run the simulation.
class Simulation {
    private:
        Ball ball1{};
        Ball ball2{};
        Button elasticButton;
        Button inelasticButton;
        Button fiveKgButton;
        Button tenKgButton;
        Button twentyKgButton;
        bool started;        
        Button startButton;
        Button stopButton;
        Button resetButton;
        bool isElastic;
    public:
        Simulation(); 
        void drawSimulation();
        void drawScreen();
        void drawObjects();
        void updatePositions();
        void getInput();
        void setInitialValues();
};