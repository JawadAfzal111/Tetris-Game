
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <fstream>
#include <ctime>
#include <string>
#include <iostream>

using namespace sf;
using namespace std;

// --- GLOBAL VARIABLES & CONSTANTS ---
const int ROWS = 20;
const int COLS = 10;

int grid[ROWS][COLS] = { 0 };

struct Block {
    int x, y;
} current[4], previous[4];

// Enum for Difficulty Levels
enum Difficulty { BEGINNER, MEDIUM, ADVANCED };

// Tetromino definitions
int shapes[7][4] = {
    1, 3, 5, 7, // I
    2, 4, 5, 7, // Z
    3, 5, 4, 6, // S
    3, 5, 4, 7, // T
    2, 3, 5, 7, // L
    3, 5, 7, 6, // J
    2, 3, 4, 5  // O
};

// --- HELPER FUNCTIONS ---

bool isValid() {
    for (int i = 0; i < 4; i++) {
        if (current[i].x < 0 || current[i].x >= COLS || current[i].y >= ROWS || grid[current[i].y][current[i].x])
            return false;
    }
    return true;
}

void initializeGame(int& score) {
    score = 0;
    // Reset Grid
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            grid[i][j] = 0;

    // Reset First Block
    int shapeIndex = rand() % 7;
    for (int i = 0; i < 4; i++) {
        current[i].x = shapes[shapeIndex][i] % 2 + COLS / 2 - 1;
        current[i].y = shapes[shapeIndex][i] / 2;
    }
}

// Updated Display Screen to handle Levels
void displayStartScreen(RenderWindow& window, Sprite& startScreen, Font& font, Text& highScoreText, Difficulty& selectedLevel) {
    
    Text titleText("SELECT LEVEL", font, 35);
    titleText.setPosition(80, 100);
    titleText.setFillColor(Color::White);

    Text beginnerText("1. Beginner", font, 25);
    beginnerText.setPosition(120, 180);
    
    Text mediumText("2. Medium", font, 25);
    mediumText.setPosition(120, 230);

    Text advancedText("3. Advanced", font, 25);
    advancedText.setPosition(120, 280);

    Text exitText("Exit", font, 25);
    exitText.setPosition(160, 350);

    bool displayMenu = true;
    while (displayMenu && window.isOpen()) {
        
        // Hover Effect Logic
        Vector2i mousePos = Mouse::getPosition(window);
        
        beginnerText.setFillColor(Color::White);
        mediumText.setFillColor(Color::White);
        advancedText.setFillColor(Color::White);
        exitText.setFillColor(Color::White);

        if (mousePos.x > 100 && mousePos.x < 300) {
            if (mousePos.y > 180 && mousePos.y < 210) beginnerText.setFillColor(Color::Green);
            else if (mousePos.y > 230 && mousePos.y < 260) mediumText.setFillColor(Color::Yellow);
            else if (mousePos.y > 280 && mousePos.y < 310) advancedText.setFillColor(Color::Red);
            else if (mousePos.y > 350 && mousePos.y < 380) exitText.setFillColor(Color::Red);
        }

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();

            if (event.type == Event::MouseButtonPressed) {
                if (event.mouseButton.button == Mouse::Left) {
                    
                    // Beginner Click
                    if (mousePos.x > 100 && mousePos.x < 300 && mousePos.y > 180 && mousePos.y < 210) {
                        selectedLevel = BEGINNER;
                        displayMenu = false;
                    }
                    // Medium Click
                    if (mousePos.x > 100 && mousePos.x < 300 && mousePos.y > 230 && mousePos.y < 260) {
                        selectedLevel = MEDIUM;
                        displayMenu = false;
                    }
                    // Advanced Click
                    if (mousePos.x > 100 && mousePos.x < 300 && mousePos.y > 280 && mousePos.y < 310) {
                        selectedLevel = ADVANCED;
                        displayMenu = false;
                    }
                    // Exit Click
                    if (mousePos.x > 100 && mousePos.x < 300 && mousePos.y > 350 && mousePos.y < 380) {
                        window.close();
                    }
                }
            }
        }

        window.clear(Color::Black);
        window.draw(startScreen); // Background image
        window.draw(titleText);
        window.draw(beginnerText);
        window.draw(mediumText);
        window.draw(advancedText);
        window.draw(exitText);
        window.draw(highScoreText); // Show high score on menu
        window.display();
    }
}

// --- MAIN FUNCTION ---
int main() {
    cout << "Program Started..." << endl;
    srand(static_cast<unsigned>(time(0)));

    RenderWindow window(VideoMode(400, 480), "Tetris - Project by Hasnain and Junaid");
    window.setFramerateLimit(60);

    Texture tileTexture, backgroundTexture, frameTexture, startTexture, gameOverTexture;

    // Loading resources
    if (!tileTexture.loadFromFile("images/tiles.png") ||
        !backgroundTexture.loadFromFile("images/background.png") ||
        !frameTexture.loadFromFile("images/frame.png") ||
        
        !gameOverTexture.loadFromFile("images/gameover.png")) {
        
        cout << "ERROR: Images not found! Ensure 'images' folder exists with png files." << endl;
    }

    Sprite tile(tileTexture), background(backgroundTexture), frame(frameTexture), startScreen(startTexture), gameOverScreen(gameOverTexture);

    // Frame Resizing
    frame.setScale(1.1f, 1.1f); 
    frame.setPosition(-15, -10); 

    Font font;
    if (!font.loadFromFile("fonts/arial.ttf")) {
        cout << "Error: Font not found!" << endl;
    }

    Text scoreText("", font), highScoreText("", font), levelText("", font), pauseText("", font);

    // Styling Text
    scoreText.setCharacterSize(20);
    scoreText.setFillColor(Color::Cyan);
    scoreText.setPosition(250, 10);

    highScoreText.setCharacterSize(20);
    highScoreText.setFillColor(Color::Yellow);
    highScoreText.setPosition(250, 40);

    levelText.setCharacterSize(20);
    levelText.setFillColor(Color::Green);
    levelText.setPosition(250, 70);

    pauseText.setCharacterSize(40);
    pauseText.setFillColor(Color::Red);
    pauseText.setString("PAUSED");
    pauseText.setPosition(120, 200);

    int dx = 0;
    bool rotate = false;
    int colorNum = 1;
    float timer = 0, delay = 0.3f;
    int score = 0, highScore = 0;
    bool isPaused = false;
    
    Difficulty currentDifficulty = BEGINNER;

    // Load Highscore
    ifstream inputFile("highscore.txt");
    if (inputFile.is_open()) {
        inputFile >> highScore;
        inputFile.close();
    }
    highScoreText.setString("High Score: " + to_string(highScore));

    // Show Start Screen with Levels
    displayStartScreen(window, startScreen, font, highScoreText, currentDifficulty);

    // Set Initial Speed based on Level
    string levelName = "";
    if (currentDifficulty == BEGINNER) { delay = 0.5f; levelName = "Beginner"; }
    else if (currentDifficulty == MEDIUM) { delay = 0.3f; levelName = "Medium"; }
    else if (currentDifficulty == ADVANCED) { delay = 0.1f; levelName = "Advanced"; }

    Clock clock;

    // Initialize first block
    int shapeIndex = rand() % 7;
    for (int i = 0; i < 4; i++) {
        current[i].x = shapes[shapeIndex][i] % 2 + COLS / 2 - 1;
        current[i].y = shapes[shapeIndex][i] / 2;
    }

    // --- GAME LOOP ---
    while (window.isOpen()) {
        float elapsedTime = clock.getElapsedTime().asSeconds();
        clock.restart();

        if (!isPaused) {
            timer += elapsedTime;
        }

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();

            if (event.type == Event::KeyPressed) {
                if (event.key.code == Keyboard::P) {
                    isPaused = !isPaused;
                }

                if (!isPaused) {
                    if (event.key.code == Keyboard::Up) rotate = true;
                    else if (event.key.code == Keyboard::Left) dx = -1;
                    else if (event.key.code == Keyboard::Right) dx = 1;
                }
            }
        }

        if (!isPaused) {
            if (Keyboard::isKeyPressed(Keyboard::Down)) delay = 0.05f;

            // Move Left/Right
            for (int i = 0; i < 4; i++) {
                previous[i] = current[i];
                current[i].x += dx;
            }
            if (!isValid()) {
                for (int i = 0; i < 4; i++) current[i] = previous[i];
            }

            // Rotation Logic
            if (rotate) {
                Block center = current[1];
                for (int i = 0; i < 4; i++) {
                    int x = current[i].y - center.y;
                    int y = current[i].x - center.x;
                    current[i].x = center.x - x;
                    current[i].y = center.y + y;
                }
                if (!isValid()) {
                    for (int i = 0; i < 4; i++) current[i] = previous[i];
                }
            }

            // Falling Logic
            if (timer > delay) {
                for (int i = 0; i < 4; i++) {
                    previous[i] = current[i];
                    current[i].y += 1;
                }

                if (!isValid()) {
                    for (int i = 0; i < 4; i++)
                        grid[previous[i].y][previous[i].x] = colorNum;

                    colorNum = 1 + rand() % 7;
                    shapeIndex = rand() % 7;
                    for (int i = 0; i < 4; i++) {
                        current[i].x = shapes[shapeIndex][i] % 2 + COLS / 2 - 1;
                        current[i].y = shapes[shapeIndex][i] / 2;
                    }

                    if (!isValid()) {
                        // --- GAME OVER ---
                        if (score > highScore) {
                            highScore = score;
                            ofstream outputFile("highscore.txt");
                            if (outputFile.is_open()) {
                                outputFile << highScore;
                                outputFile.close();
                            }
                        }

                        window.clear();
                        window.draw(gameOverScreen);
                        
                        // Show final score on Game Over screen
                        Text finalScore("Score: " + to_string(score), font, 30);
                        finalScore.setPosition(130, 300);
                        finalScore.setFillColor(Color::White);
                        window.draw(finalScore);

                        window.display();

                        sf::sleep(sf::seconds(2));

                        // Go back to Menu to pick level again
                        initializeGame(score); 
                        displayStartScreen(window, startScreen, font, highScoreText, currentDifficulty);
                        
                        // Reset speed based on new selection
                        if (currentDifficulty == BEGINNER) { delay = 0.5f; levelName = "Beginner"; }
                        else if (currentDifficulty == MEDIUM) { delay = 0.3f; levelName = "Medium"; }
                        else if (currentDifficulty == ADVANCED) { delay = 0.1f; levelName = "Advanced"; }
                        
                        timer = 0;
                    }
                }
                timer = 0;
            }

            // Line Clearing & Scoring
            int k = ROWS - 1;
            for (int i = ROWS - 1; i >= 0; i--) {
                int count = 0;
                for (int j = 0; j < COLS; j++) {
                    if (grid[i][j]) count++;
                    grid[k][j] = grid[i][j];
                }
                if (count < COLS)
                    k--;
                else {
                    // Score calculation based on Level
                    int points = 10;
                    if (currentDifficulty == MEDIUM) points = 20;
                    if (currentDifficulty == ADVANCED) points = 30;
                    
                    score += points;
                }
            }
        }

        dx = 0;
        rotate = false;
        
        // Reset delay if Down key is released (Back to level speed)
        if (!Keyboard::isKeyPressed(Keyboard::Down)) {
             if (currentDifficulty == BEGINNER) delay = 0.5f;
             else if (currentDifficulty == MEDIUM) delay = 0.3f;
             else if (currentDifficulty == ADVANCED) delay = 0.1f;
        }

        // --- DRAWING ---
        window.clear(Color::Black);
        window.draw(background);

        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (grid[i][j] == 0) continue;
                tile.setTextureRect(IntRect(grid[i][j] * 18, 0, 18, 18));
                tile.setPosition(j * 18.0f, i * 18.0f);
                tile.move(28.0f, 31.0f);
                window.draw(tile);
            }
        }

        for (int i = 0; i < 4; i++) {
            tile.setTextureRect(IntRect(colorNum * 18, 0, 18, 18));
            tile.setPosition(current[i].x * 18.0f, current[i].y * 18.0f);
            tile.move(28.0f, 31.0f);
            window.draw(tile);
        }

        scoreText.setString("Score: " + to_string(score));
        highScoreText.setString("High Score: " + to_string(highScore));
        levelText.setString("Level: " + levelName);

        window.draw(scoreText);
        window.draw(highScoreText);
        window.draw(levelText);

        window.draw(frame);

        if (isPaused) {
            window.draw(pauseText);
        }

        window.display();
    }

    return 0;
}
