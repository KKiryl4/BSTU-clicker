#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/System/String.hpp>
#include <iostream>
#include <fstream>
#include <cstdlib> 
#include <ctime>  
#include "gamedata.h"
#include <vector>
#include <random>
#include <SFML/Audio.hpp>
#include "theme.h"
#include "music.h"
#include "filedialog.h"
#include "musicpanel.h"

void runOPI(sf::RenderWindow& window, GameData& data);
void runKAR(sf::RenderWindow& window, GameData& data);
void runALOWS(sf::RenderWindow& window, GameData& data);
void runOAIP(sf::RenderWindow& window, GameData& data);
void runLINAL(sf::RenderWindow& window, GameData& data);