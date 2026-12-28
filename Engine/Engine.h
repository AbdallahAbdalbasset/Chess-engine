# pragma once
#include <iostream>
#include <chrono>
#include"../Helper/enum.h"
using namespace std;

class Board;
class Engine{
    public:
    static int maxDepth;
    static int threadsCount;
    static int maxValidMovesInChess;
    static chrono::steady_clock::time_point deadline;
    static bool timeUp();
    static pair<pair<int,int>,pair<pair<int,int>,int>> getTimedMove(Board& board, Color color, double seconds);
    static pair<pair<int,int>,pair<pair<int,int>,int>> getMove(Board board, Color color);
    static pair<pair<int,int>,pair<pair<int,int>,int>> search(Board board,Color color,int depth, int alpha, int beta, int threadId);
    static void prepareThreadMoves(int threadId, Board board, Color color, pair<pair<int, int>, pair<pair<int, int>, int>>& move);
    static int getScore(Board&);
    static pair<pair<int,int>,pair<pair<int,int>,int>> searchTakesOnly(Board board, Color color, int alpha, int beta, int depth, int threadId);
};