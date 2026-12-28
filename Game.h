#include "Board/Board.h"
#include "Engine/Engine.h"
#include "Helper/Helper.h"
#include "Board/Pieces/Headers/King.h"
#include "Board/Pieces/Headers/Rook.h"
#include "Board/Pieces/Headers/Queen.h"
#include "Board/Pieces/Headers/Knight.h"
#include "Board/Pieces/Headers/Pawn.h"
#include "Helper/enum.h"
#include <chrono>
#include <iostream>
#include <map>
#include <sstream>

using namespace std;

class Game{
    public:
    void startGame();
    string squareName(pair<int, int>);
    string moveName(pair<int, int> from, pair<int, int> to);
    string moveError(Board&, Color, pair<int, int> from, pair<int, int> to);
    vector<pair<pair<int, int>, pair<int, int>>> legalMoves(Board&, Color);
    void napilion(Board&);
    void knightsAndTwoRooks(Board&);
    void initialBoard(Board&);
    void promotion(Board&);
    void mateWithRook(Board&);
    void checkmateWithPromotion(Board&);
    void twoPawnsOn6(Board&);
    void lichessBuzzleMateInThree(Board&);
    void lichessBuzzleMateInThreeWithKnight(Board&);
    void testFullGame();
    void ramyGame(Board&);
    void myGame(Board&);
    void myGameMateInThree(Board&);
    void mateIn6(Board&);
    void takeInNearestMoveTest(Board&);
};

void Game::initialBoard(Board& board){
    board.initializeBoard();
}

void Game::knightsAndTwoRooks(Board& board){
    board.board[0][0] = Helper::createKing(Color::BLACK, {0, 0});
    board.board[1][6] = Helper::createKnight(Color::BLACK, {1, 6});
    board.board[2][6] = Helper::createKnight(Color::BLACK, {2, 6});

    board.board[3][3] = Helper::createKing(Color::WHITE, {3, 3});
    board.board[6][2] = Helper::createRook(Color::WHITE, {6, 2});
    board.board[5][3] = Helper::createRook(Color::WHITE, {5, 3});

    board.board[6][4] = Helper::createPawn(Color::WHITE, {6, 4});
}


void Game::napilion(Board& board){
    board.initializeBoard();
    
    board.board[5][2] = board.board[3][0];
    board.board[3][0] = nullptr;
    board.board[5][2]->position = {5, 2};

    board.board[2][3] = board.board[5][0];
    board.board[5][0] = nullptr;
    board.board[2][3]->position = {2, 3};

    board.board[4][6] = nullptr;
}

void Game::promotion(Board& board){
    board.board[0][6] = Helper::createPawn(Color::WHITE, {0, 6});
    board.board[1][6] = Helper::createRook(Color::WHITE, {1, 6});

    board.board[0][7] = Helper::createPawn(Color::BLACK, {0, 7});
    board.board[1][7] = Helper::createRook(Color::BLACK, {1, 7});
    board.board[7][7] = Helper::createKing(Color::BLACK, {7, 7});
}

void Game::mateWithRook(Board& board){
    board.board[0][1] = Helper::createRook(Color::WHITE, {0, 1});
    board.board[1][1] = Helper::createKing(Color::WHITE, {1, 1});

    board.board[7][7] = Helper::createKing(Color::BLACK, {7, 7});
}



void Game::checkmateWithPromotion(Board& board){
    board.board[6][1] = Helper::createRook(Color::WHITE, {6, 1});
    board.board[7][6] = Helper::createPawn(Color::WHITE, {7, 6});
    board.board[0][7] = Helper::createKing(Color::WHITE, {0, 7});

    board.board[0][0] = Helper::createKing(Color::BLACK, {0, 0});
}


void Game::twoPawnsOn6(Board& board){
    board.board[0][0] = Helper::createKing(Color::WHITE, {0, 0});

    board.board[7][0] = Helper::createKing(Color::BLACK, {7, 0});
    board.board[7][6] = Helper::createPawn(Color::WHITE, {7, 6});
    board.board[6][6] = Helper::createPawn(Color::WHITE, {6, 6});
}

void Game::lichessBuzzleMateInThree(Board& board){
    board.board[7][1] = Helper::createPawn(Color::WHITE, {7, 1});
    board.board[6][1] = Helper::createPawn(Color::WHITE, {6, 1});
    board.board[5][1] = Helper::createPawn(Color::WHITE, {5, 1});

    board.board[6][0] = Helper::createKing(Color::WHITE, {6, 0});

    board.board[3][2] = Helper::createBishop(Color::WHITE, {3, 2});
    board.board[6][4] = Helper::createBishop(Color::WHITE, {6, 4});

    board.board[7][2] = Helper::createRook(Color::WHITE, {7, 2});
    
    board.board[3][4] = Helper::createKnight(Color::WHITE, {3, 4});


    board.board[7][5] = Helper::createPawn(Color::BLACK, {7, 5});
    board.board[6][6] = Helper::createPawn(Color::BLACK, {6, 6});
    board.board[5][6] = Helper::createPawn(Color::BLACK, {5, 6});
    board.board[4][5] = Helper::createPawn(Color::BLACK, {4, 5});

    board.board[6][7] = Helper::createKing(Color::BLACK, {6, 7});

    board.board[5][7] = Helper::createRook(Color::BLACK, {5, 7});

    board.board[2][7] = Helper::createBishop(Color::BLACK, {2, 7});
    board.board[4][6] = Helper::createBishop(Color::BLACK, {4, 6});

    board.board[0][4] = Helper::createQueen(Color::BLACK, {0, 4});
    board.board[1][3] = Helper::createRook(Color::BLACK, {1, 3});

    board.board[4][4] = Helper::createKnight(Color::BLACK, {4, 4});
}

void Game::lichessBuzzleMateInThreeWithKnight(Board& board){
    board.board[7][2] = Helper::createPawn(Color::WHITE, {7, 2});
    board.board[7][0] = Helper::createKing(Color::WHITE, {7, 0});
    board.board[6][1] = Helper::createBishop(Color::WHITE, {6, 1});
    board.board[6][0] = Helper::createRook(Color::WHITE, {7, 0});

    board.board[4][4] = Helper::createBishop(Color::BLACK, {4, 4});
    board.board[4][1] = Helper::createKnight(Color::BLACK, {4, 1});
    board.board[6][7] = Helper::createKing(Color::BLACK, {6, 7});
}

void Game::ramyGame(Board& board){
    
    board.whiteKingSideCasle = false;
    board.blackKingSideCasle = false;
    board.whiteQueenSideCasle = false;
    board.blackQueenSideCasle = false;

    board.board[7][7] = Helper::createRook(Color::WHITE, {7, 7});
    board.board[7][6] = Helper::createKing(Color::WHITE, {7, 6});
    board.board[1][0] = Helper::createKing(Color::WHITE, {1, 0});

}

void Game::myGame(Board& board){
    board.board[1][4] = Helper::createPawn(Color::BLACK, {1, 4});
    board.board[3][4] = Helper::createPawn(Color::BLACK, {3, 4});
    board.board[5][2] = Helper::createPawn(Color::BLACK, {5, 2});
    board.board[5][3] = Helper::createKing(Color::BLACK, {5, 3});

    board.board[7][2] = Helper::createKing(Color::WHITE, {7, 2});
    board.board[1][1] = Helper::createPawn(Color::WHITE, {1, 1});
    board.board[2][1] = Helper::createPawn(Color::WHITE, {2, 1});
    board.board[3][3] = Helper::createPawn(Color::WHITE, {3, 3});

    board.board[3][5] = Helper::createKnight(Color::WHITE, {3, 5});
}

void Game::myGameMateInThree(Board& board){
    board.board[0][1] = Helper::createPawn(Color::WHITE, {0, 1});
    board.board[1][2] = Helper::createPawn(Color::WHITE, {1, 2});
    board.board[2][1] = Helper::createPawn(Color::WHITE, {2, 1});
    board.board[5][1] = Helper::createPawn(Color::WHITE, {5, 1});
    board.board[6][1] = Helper::createPawn(Color::WHITE, {6, 1});
    board.board[7][1] = Helper::createPawn(Color::WHITE, {7, 1});

    board.board[2][3] = Helper::createBishop(Color::WHITE, {2, 3});

    board.board[0][0] = Helper::createRook(Color::WHITE, {0, 0});
    board.board[3][5] = Helper::createRook(Color::WHITE, {3, 5});

    board.board[5][6] = Helper::createKnight(Color::WHITE, {5, 6});

    board.board[6][0] = Helper::createKing(Color::WHITE, {6, 0});

    board.board[7][3] = Helper::createQueen(Color::WHITE, {7, 3});

    board.board[0][4] = Helper::createPawn(Color::BLACK, {0, 4});
    board.board[1][6] = Helper::createPawn(Color::BLACK, {1, 6});
    board.board[4][3] = Helper::createPawn(Color::BLACK, {4, 3});
    board.board[5][4] = Helper::createPawn(Color::BLACK, {5, 4});
    board.board[6][6] = Helper::createPawn(Color::BLACK, {6, 6});
    board.board[7][5] = Helper::createPawn(Color::BLACK, {7, 5});

    board.board[2][7] = Helper::createBishop(Color::BLACK, {2, 7});

    board.board[0][7] = Helper::createRook(Color::BLACK, {0, 7});
    board.board[5][7] = Helper::createRook(Color::BLACK, {5, 7});

    board.board[2][5] = Helper::createKnight(Color::BLACK, {2, 5});

    board.board[7][6] = Helper::createKing(Color::BLACK, {7, 6});

    board.board[1][5] = Helper::createQueen(Color::BLACK, {1, 5});
}

void Game::mateIn6(Board& board){
    board.board[1][4] = Helper::createBishop(Color::WHITE, {0, 4});
    board.board[1][5] = Helper::createKing(Color::WHITE, {0, 5});
    board.board[5][3] = Helper::createBishop(Color::WHITE, {5, 3});

    board.board[3][7] = Helper::createKing(Color::BLACK, {3, 7});
}

void Game::takeInNearestMoveTest(Board& board){
    board.board[6][7] = Helper::createKing(Color::BLACK, {6, 7});
    board.board[0][5] = Helper::createPawn(Color::BLACK, {0, 5});
    board.board[1][4] = Helper::createQueen(Color::BLACK, {1, 4});
    board.board[0][0] = Helper::createKing(Color::WHITE, {0, 0});
    board.board[0][4] = Helper::createPawn(Color::WHITE, {0, 4});

}
string Game::squareName(pair<int, int> square){
    return string(1, 'a' + square.first) + char('1' + square.second);
}

string Game::moveName(pair<int, int> from, pair<int, int> to){
    if(to.first == KING_SIDE_CASLE) return "o-o";
    if(to.first == QUEEN_SIDE_CASLE) return "o-o-o";
    return squareName(from) + squareName(to);
}

// Explains why a move is not allowed, returns an empty string if the move is legal
string Game::moveError(Board& board, Color turn, pair<int, int> from, pair<int, int> to){
    if(Helper::isLegalMove(board, turn, from, to)) return "";
    if(!Helper::isInBoard(from.first, from.second))
        return "You can't castle now. The king and rook must not have moved, the squares between them must be empty, and the king can't be in, pass through or land in check.";

    map<string, string> names = {{"P","pawn"},{"R","rook"},{"N","knight"},{"B","bishop"},{"Q","queen"},{"K","king"}};
    auto piece = board.board[from.first][from.second];
    auto target = board.board[to.first][to.second];
    if(!piece) return "There is no piece on " + squareName(from) + ".";
    if(piece->color != turn) return "The " + names[piece->name] + " on " + squareName(from) + " is not yours, you are playing " + (turn == Color::WHITE ? "white (W)." : "black (B).");
    if(from == to) return "The piece has to move to a different square.";
    if(target && target->color == turn) return "Your own " + names[target->name] + " is on " + squareName(to) + ".";
    if(find(piece->moves.begin(), piece->moves.end(), to) == piece->moves.end())
        return "The " + names[piece->name] + " on " + squareName(from) + " can't move to " + squareName(to) + ". Type " + squareName(from) + " to see its moves.";
    return Helper::isCheck(board, turn) ? "You are in check, and that move doesn't stop it." : "That move would put your king in check.";
}

vector<pair<pair<int, int>, pair<int, int>>> Game::legalMoves(Board& board, Color color){
    vector<pair<pair<int, int>, pair<int, int>>> legal;
    for(int i = 0;i<8;i++)
        for(int j = 0;j<8;j++){
            if(!board.board[i][j] || board.board[i][j]->color != color) continue;
            for(auto& to:board.board[i][j]->moves)
                if(Helper::isLegalMove(board, color, {i, j}, to)) legal.push_back({{i, j}, to});
        }
    return legal;
}

void Game::startGame(){
    const string help = "  e2e4     move a piece from e2 to e4\n"
                        "  e2       show where the piece on e2 can go\n"
                        "  o-o      castle king side (o-o-o for queen side)\n"
                        "  go       let the engine play this move for you\n"
                        "  help     show this list\n"
                        "  quit     leave the game\n"
                        "Pawns promote to a queen. To take en passant, type the square your pawn lands on, like e5d6.\n";
    // Reads a line in lower case without spaces and dashes, so "E2 - E4" is the same as "e2e4"
    auto readInput = [](string& s){
        string line;
        if(!getline(cin, line)) return false;
        s = "";
        for(unsigned char ch:line) if(!isspace(ch) && ch != '-') s += tolower(ch);
        return true;
    };

    string input;
    cout<<"Welcome to chess!"<<endl;

    // Difficulty: more thinking time makes the engine stronger
    int seconds = 0;
    while(seconds == 0){
        cout<<"Difficulty: how many seconds can the engine think per move? 1 (easiest) to 60 (hardest), Enter for 5: "<<flush;
        string line, word, extra;
        if(!getline(cin, line)) return;
        istringstream words(line);
        words>>word>>extra;
        if(word == "quit") return;
        if(word == "") seconds = 5;
        else if(extra == "" && word.size() <= 2 && word.find_first_not_of("0123456789") == string::npos) seconds = stoi(word);
        if(seconds < 1 || seconds > 60){
            cout<<"Please type a whole number from 1 to 60."<<endl;
            seconds = 0;
        }
    }

    do{
        cout<<"Play as white (w), black (b), or two players (2)? "<<flush;
        if(!readInput(input) || input == "quit") return;
    }while(input != "w" && input != "white" && input != "b" && input != "black" && input != "2");
    bool enginePlays[2] = {input[0] == 'b', input[0] == 'w'}; // Indexed by Color

    Board board;
    initialBoard(board);
    board.prepareMoves();
    Color turn = Color::WHITE;
    string lastMove;

    while(1){
        string player = turn == Color::WHITE ? "White" : "Black";
        auto legal = legalMoves(board, turn);
        bool check = Helper::isCheck(board, turn);

        board.printBoard();
        cout<<endl;
        if(lastMove != "") cout<<lastMove<<endl;
        if(legal.empty()){
            if(check) cout<<"Checkmate! "<<(turn == Color::WHITE ? "Black" : "White")<<" wins."<<endl;
            else cout<<"Stalemate, the game is a draw."<<endl;
            return;
        }
        if(Helper::isDraw(board)){ cout<<"Only the kings are left, the game is a draw."<<endl; return; }
        if(check) cout<<player<<" is in check!"<<endl;

        pair<int, int> from, to;
        bool engineMove = enginePlays[turn];
        while(!engineMove){
            cout<<player<<" to move (or help): "<<flush;
            if(!readInput(input) || input == "quit"){ cout<<"Bye!"<<endl; return; }
            if(input == "") continue;
            if(input == "help"){ cout<<help; continue; }
            if(input == "go"){ engineMove = true; break; }

            if(input.size() == 5 && input[4] == 'q') input.pop_back(); // e7e8q
            if(input == "oo" || input == "00") to = {KING_SIDE_CASLE, -1}, from = {-1, -1};
            else if(input == "ooo" || input == "000") to = {QUEEN_SIDE_CASLE, -1}, from = {-1, -1};
            else{
                bool valid = input.size() == 2 || input.size() == 4;
                for(size_t i = 0;valid && i<input.size();i+=2)
                    valid = input[i] >= 'a' && input[i] <= 'h' && input[i+1] >= '1' && input[i+1] <= '8';
                if(!valid){
                    cout<<"I don't understand \""<<input<<"\". Type a move like e2e4 (letters a-h, numbers 1-8), or help."<<endl;
                    continue;
                }
                if(input.size() == 2) input += input;
                else input += "m";

                auto move = Helper::decodeMove(input);
                from = move.first;
                to = move.second;
                auto piece = board.board[from.first][from.second];
                bool king = piece && piece->name == "K" && piece->color == turn;

                if(input.size() == 4){// Only a square was typed, show the moves of its piece
                    if(!piece || piece->color != turn){ cout<<moveError(board, turn, from, to)<<endl; continue; }
                    string squares;
                    for(auto& m:legal) if(m.first == from) squares += " " + squareName(m.second);
                    if(king && Helper::isLegalMove(board, turn, {-1, -1}, {KING_SIDE_CASLE, -1})) squares += " o-o";
                    if(king && Helper::isLegalMove(board, turn, {-1, -1}, {QUEEN_SIDE_CASLE, -1})) squares += " o-o-o";
                    cout<<squareName(from)<<(squares == "" ? " has no legal moves." : " can go to:" + squares)<<endl;
                    continue;
                }
                // Castling typed as a king move, like e1g1
                if(king && from == make_pair(4, turn == Color::WHITE ? 0 : 7) && to.second == from.second && abs(to.first - from.first) == 2){
                    to = {to.first == 6 ? KING_SIDE_CASLE : QUEEN_SIDE_CASLE, -1};
                    from = {-1, -1};
                }
            }

            string error = moveError(board, turn, from, to);
            if(error == "") break;
            cout<<error<<endl;
        }

        if(engineMove){
            cout<<"Engine is thinking (up to "<<seconds<<(seconds == 1 ? " second" : " seconds")<<")..."<<endl;
            auto best = Engine::getTimedMove(board, turn, seconds);
            from = best.first;
            to = best.second.first;
            if(!Helper::isLegalMove(board, turn, from, to)) from = legal[0].first, to = legal[0].second;
        }

        lastMove = player + (engineMove ? " (engine)" : "") + " played " + moveName(from, to);
        Helper::playMove(board, turn, from, to, from.first == -1 ? nullptr : board.board[from.first][from.second], nullptr, 100);
        turn = turn == Color::WHITE ? Color::BLACK : Color::WHITE;
    }
}

void Game::testFullGame() {
    Board board;
    initialBoard(board);

    board.prepareMoves();
    bool turn = 1;
    int cnt = 1;
    map<int, char>mp;
    mp[0] = 'A';
    mp[1] = 'B';
    mp[2] = 'C';
    mp[3] = 'D';
    mp[4] = 'E';
    mp[5] = 'F';
    mp[6] = 'G';
    mp[7] = 'H';
    chrono::duration<double> duration;
    chrono::duration<double> maxi;
    board.printBoard();
    while(1){
        auto start = chrono::high_resolution_clock::now();
        auto move = Engine::getMove(board, turn?Color::WHITE:Color::BLACK);
        auto end = chrono::high_resolution_clock::now();
        auto cur = chrono::duration_cast<chrono::seconds>(end - start);
        duration += cur;
        if(cur.count() > maxi.count()) maxi = cur;
        
        if(move.second.first.first == KING_SIDE_CASLE||move.second.first.first==QUEEN_SIDE_CASLE)
            Helper::playMove(board,turn?Color::WHITE:Color::BLACK, move.first, move.second.first, nullptr, nullptr, 100);
        else if(move.first.first != -1)
            Helper::playMove(board, turn?Color::WHITE:Color::BLACK, move.first, move.second.first, board.board[move.first.first][move.first.second], nullptr, 100);
        else{
            cout<<"The end"<<endl;
            return;
        }
        board.printBoard();
        cout<<"Cur move time: "<<cur.count()<<endl;
        cout<<"Max move time: "<<maxi.count()<<endl;
        cout<<"Total time: "<<duration.count()<<endl;
        cnt++;
        turn = !turn;
    }
}
