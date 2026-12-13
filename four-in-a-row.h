//Introduction: A 2D version of the classic game Connect Four where players mark a gridinsteadofdropping counters.  
//Board: A 6 x 7 grid (six rows, seven columns). 
// Rules: The first player places an 'X' in the bottom-most square of any column. Subsequent playerstaketurns placing their mark in the lowest available square of any column. 
// Winning Condition: The first player to get four of their marks in a row horizontally, vertically, ordiagonallywins
#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
