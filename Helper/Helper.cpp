#include "Helper.h"
#include "../Board/Board.h"
#include <iostream>
#include "../Board/Pieces/Headers/Piece.h"
#include "../Board/Pieces/Headers/Pawn.h"
#include "../Board/Pieces/Headers/Rook.h"
#include "../Board/Pieces/Headers/Knight.h"
#include "../Board/Pieces/Headers/Bishop.h"
#include "../Board/Pieces/Headers/Queen.h"
#include "../Board/Pieces/Headers/King.h"
#include "enum.h"
#include "../Engine/Engine.h"
using namespace std;

DataStore Helper::dataStore(Engine::threadsCount);

bool Helper::isInBoard(int i, int j){
    return (i>=0 && i<8 && j>=0 && j<8);
}

bool Helper::isEmptySquare(Board& board, int i, int j){
    if(!isInBoard(i, j)) return false;
    return board.board[i][j] == nullptr;
}

bool Helper::haveOpponentPiece(Board& board, Color color, int i, int j){
    if(!isInBoard(i, j) || isEmptySquare(board, i, j)) return false;
    return board.board[i][j]->color != color;
}

bool Helper::isCheck(Board& board, Color color){
    for(int row=0;row<8;row++){
        for(int col=0;col<8;col++) {
            if(board.board[row][col] == nullptr) continue;
            if(board.board[row][col]->color == color) continue;

            for(auto newPositoin:board.board[row][col]->moves){
                if(!Helper::isInBoard(newPositoin.first, newPositoin.second))continue;
                if(board.board[newPositoin.first][newPositoin.second] == nullptr) continue;
                if(board.board[newPositoin.first][newPositoin.second]->color != color) continue;
                if(board.board[newPositoin.first][newPositoin.second]->name=="K") return true;
            }
        }
    }
    return false;
}
bool Helper::isCheckMate(Board board, Color color, int threadId){
    // first get all pieces attack the king 
    // then for each attack looking for piece being set as a block
    if(!isCheck(board, color))return false;
    
    bool isNotcheckMate = false;
    for(int row=0;row<8;row++){
        for(int col=0;col<8;col++) {
            if(board.board[row][col] == nullptr) continue;
            if(board.board[row][col]->color != color) continue;
            
            auto moves = board.board[row][col]->moves;
            for(pair<int, int> newPosition:moves) {

                if(!isValidMove(board, newPosition, color))continue;

                // Try this move
                shared_ptr<Piece> fromPiece = board.board[row][col];
                shared_ptr<Piece> toPiece = board.board[newPosition.first][newPosition.second];
                vector<bool> casleData = {board.whiteKingSideCasle, board.whiteQueenSideCasle, board.blackKingSideCasle, board.blackQueenSideCasle};
                Helper::playMove(board, color, {row, col}, newPosition, fromPiece, nullptr, threadId);
                                
                if(!isCheck(board, color)) isNotcheckMate = true;

                // Undo this move
                Helper::unPlayMove(board, color, newPosition, {row, col}, fromPiece, toPiece, casleData, threadId);

                if(isNotcheckMate) return false;
            }
        }
    }
    return true;
}

void Helper::kingSideCasle(Board& board, Color color){
    if(color == Color::WHITE){
        assert(board.board[4][0]->name == "K"&&board.board[7][0]->name == "R");
        board.whiteKingSideCasle = false;
        board.whiteQueenSideCasle = false;
        board.board[6][0] = board.board[4][0];
        board.board[5][0] = board.board[7][0];
        board.board[4][0] = nullptr;
        board.board[7][0] = nullptr;
        board.board[6][0]->position = {6, 0};
        board.board[5][0]->position = {5, 0};
        
    }else{
        assert(board.board[4][7]->name == "K"&&board.board[7][7]->name == "R");
        board.blackKingSideCasle = false;
        board.blackQueenSideCasle = false;
        board.board[6][7] = board.board[4][7];
        board.board[5][7] = board.board[7][7];
        board.board[7][7] = nullptr;
        board.board[4][7] = nullptr;
        board.board[6][7]->position = {6, 7};
        board.board[5][7]->position = {5, 7};
    }

}
void Helper::queenSideCasle(Board& board, Color color){
    if(color == Color::WHITE){
        assert(board.board[4][0]->name == "K"&&board.board[0][0]->name == "R");
        board.whiteKingSideCasle = false;
        board.whiteQueenSideCasle = false;
        board.board[2][0] = board.board[4][0];
        board.board[3][0] = board.board[0][0];
        board.board[4][0] = nullptr;
        board.board[0][0] = nullptr;
        board.board[2][0]->position = {2, 0};
        board.board[3][0]->position = {3, 0};
    }else{
        assert(board.board[4][7]->name == "K"&&board.board[0][7]->name == "R");
        board.blackKingSideCasle = false;
        board.blackQueenSideCasle = false;
        board.board[2][7] = board.board[4][7];
        board.board[3][7] = board.board[0][7];
        board.board[4][7] = nullptr;
        board.board[0][7] = nullptr;
        board.board[2][7]->position = {2, 7};
        board.board[3][7]->position = {3, 7};
    }

}
void Helper::kingSideUncasle(Board& board, Color color){
    if(color == Color::WHITE){
        assert(board.board[6][0]->name == "K"&&board.board[5][0]->name == "R");
        board.board[4][0] = board.board[6][0];
        board.board[7][0] = board.board[5][0];
        board.board[6][0] = nullptr;
        board.board[5][0] = nullptr;
        board.board[4][0]->position = {4, 0};
        board.board[7][0]->position = {7, 0};
    }else{
        assert(board.board[6][7]->name == "K"&&board.board[5][7]->name == "R");
        board.board[4][7] = board.board[6][7];
        board.board[7][7] = board.board[5][7];
        board.board[6][7] = nullptr;
        board.board[5][7] = nullptr;
        board.board[4][7]->position = {4, 7};
        board.board[7][7]->position = {7, 7};
    }
}

void Helper::queenSideUncasle(Board& board, Color color){
    if(color == Color::WHITE){
        assert(board.board[2][0]->name == "K"&&board.board[3][0]->name == "R");
        board.board[4][0] = board.board[2][0];
        board.board[0][0] = board.board[3][0];
        board.board[2][0] = nullptr;
        board.board[3][0] = nullptr;
        board.board[4][0]->position = {4, 0};
        board.board[0][0]->position = {0, 0};
    }else{
        assert(board.board[2][7]->name == "K"&&board.board[3][7]->name == "R");
        board.board[4][7] = board.board[2][7];
        board.board[0][7] = board.board[3][7];
        board.board[2][7] = nullptr;
        board.board[3][7] = nullptr;
        board.board[4][7]->position = {4, 7};
        board.board[0][7]->position = {0, 7};
    }

    
}

void Helper::playMove(Board& board, Color color, pair<int, int> from, pair<int, int> to, shared_ptr<Piece> fromPiece, shared_ptr<Piece> toPiece, int threadId){
    dataStore.push(board, threadId);// Save moves
    board.enPassant = {-1, -1};

    if(to.first == KING_SIDE_CASLE) {kingSideCasle(board, color);}
    else if(to.first == QUEEN_SIDE_CASLE) {queenSideCasle(board, color);}
    else{
        if(isEnPassant(board, from, to)) board.board[to.first][from.second] = nullptr;
        if(fromPiece && fromPiece->name == "P" && abs(to.second - from.second) == 2) board.enPassant = {from.first, (from.second + to.second) / 2};

        if(fromPiece) fromPiece->position = to;
        board.board[to.first][to.second] = fromPiece;
    
        if(toPiece) toPiece->position = from;
        board.board[from.first][from.second] = toPiece;

        if(fromPiece && (to.second == 0 || to.second == 7) && fromPiece->name == "P"){// Promotion
            board.board[to.first][to.second] = createQueen(fromPiece->color, fromPiece->position);
        }

        // Castling is lost once a king or rook leaves its square, or a rook is taken
        auto touches = [&](int i, int j){ return from == make_pair(i, j) || to == make_pair(i, j); };
        if(touches(4, 0) || touches(7, 0)) board.whiteKingSideCasle = false;
        if(touches(4, 0) || touches(0, 0)) board.whiteQueenSideCasle = false;
        if(touches(4, 7) || touches(7, 7)) board.blackKingSideCasle = false;
        if(touches(4, 7) || touches(0, 7)) board.blackQueenSideCasle = false;
    }
    
    board.prepareMoves();
    //board.reprepareMoves(from, to);
}

void Helper::unPlayMove(Board& board, Color color, pair<int, int> from, pair<int, int> to, shared_ptr<Piece> fromPiece, shared_ptr<Piece> toPiece, vector<bool>& casleData, int threadId){    

    if(from.first == KING_SIDE_CASLE) {kingSideUncasle(board, color);}
    else if(from.first == QUEEN_SIDE_CASLE) {queenSideUncasle(board, color);}
    else{
        if(fromPiece) fromPiece->position = to;
        board.board[to.first][to.second] = fromPiece;
    
        if(toPiece) toPiece->position = from;
        board.board[from.first][from.second] = toPiece;

        // A pawn that changed file without taking a piece on its square took en passant
        if(fromPiece && fromPiece->name == "P" && !toPiece && from.first != to.first)
            board.board[from.first][to.second] = createPawn(color == Color::WHITE ? Color::BLACK : Color::WHITE, {from.first, to.second});
    }

    board.whiteKingSideCasle = casleData[0];
    board.whiteQueenSideCasle = casleData[1];
    board.blackKingSideCasle = casleData[2];
    board.blackQueenSideCasle = casleData[3];

    dataStore.pop(board, threadId);
    //board.reprepareMoves(from, to);
}

bool Helper::isValidMove(Board& board, pair<int, int> to, Color color){
    // We should not take our own pieces
    if(board.board[to.first][to.second] != nullptr
    && board.board[to.first][to.second]->color == color)return false;

    return true;
}

bool Helper::isEnPassant(Board& board, pair<int, int> from, pair<int, int> to){
    if(isEmptySquare(board, from.first, from.second) || !isEmptySquare(board, to.first, to.second)) return false;
    return board.board[from.first][from.second]->name == "P" && from.first != to.first;
}

bool Helper::isLegalMove(Board& board, Color color, pair<int, int> from, pair<int, int> to){
    // The move must not leave our own king in check
    auto isSafe = [&](pair<int, int> from, pair<int, int> to){
        Board copy = copyBoard(board);
        if(isEnPassant(copy, from, to)) copy.board[to.first][from.second] = nullptr;
        copy.board[to.first][to.second] = copy.board[from.first][from.second];
        copy.board[from.first][from.second] = nullptr;
        copy.prepareMoves();
        return !isCheck(copy, color);
    };

    int row = color == Color::WHITE ? 0 : 7;
    if(to.first == KING_SIDE_CASLE) return board.canKingSideCasle(color) && isSafe({4, row}, {5, row}) && isSafe({4, row}, {6, row});
    if(to.first == QUEEN_SIDE_CASLE) return board.canQueenSideCasle(color) && isSafe({4, row}, {3, row}) && isSafe({4, row}, {2, row});
    if(!isInBoard(from.first, from.second) || !isInBoard(to.first, to.second)) return false;

    auto piece = board.board[from.first][from.second];
    if(piece == nullptr || piece->color != color || !isValidMove(board, to, color)) return false;
    if(find(piece->moves.begin(), piece->moves.end(), to) == piece->moves.end()) return false;
    return isSafe(from, to);
}

shared_ptr<Piece> Helper::createPawn(Color color, pair<int, int> position){
    shared_ptr<Piece> pawn = make_shared<Pawn>();
    pawn->position = position;
    pawn->name = "P";
    pawn->value = 100;
    pawn->color = color;
    return pawn;
}  

shared_ptr<Piece> Helper::createRook(Color color, pair<int, int> position){
    shared_ptr<Piece> rook = make_shared<Rook>();
    rook->position = position;
    rook->name = "R";
    rook->value = 500;
    rook->color = color;
    return rook;
}

shared_ptr<Piece> Helper::createKnight(Color color, pair<int, int> position){
    shared_ptr<Piece> knight = make_shared<Knight>();
    knight->position = position;
    knight->name = "N";
    knight->value = 300;
    knight->color = color;
    return knight;
}

shared_ptr<Piece> Helper::createBishop(Color color, pair<int, int> position){
    shared_ptr<Piece> bishop = make_shared<Bishop>();
    bishop->position = position;
    bishop->name = "B";
    bishop->value = 300;
    bishop->color = color;
    return bishop;
}

shared_ptr<Piece> Helper::createQueen(Color color, pair<int, int> position){
    shared_ptr<Piece> queen = make_shared<Queen>();
    queen->position = position;
    queen->name = "Q";
    queen->value = 900;
    queen->color = color;
    return queen;
}

shared_ptr<Piece> Helper::createKing(Color color, pair<int, int> position){
    shared_ptr<Piece> king = make_shared<King>();
    king->position = position;
    king->name = "K";
    king->value = 0;
    king->color = color;
    return king;
}

Board Helper::copyBoard(Board board){
    Board copy;
    copy.whiteKingSideCasle = board.whiteKingSideCasle;
    copy.whiteQueenSideCasle = board.whiteQueenSideCasle;
    copy.blackKingSideCasle = board.blackKingSideCasle;
    copy.blackQueenSideCasle = board.blackQueenSideCasle;
    copy.lastMove = board.lastMove;
    copy.enPassant = board.enPassant;
    
    for(int i = 0;i<8;i++){
        for(int j = 0;j<8;j++){
            if(board.board[i][j]== nullptr) continue;

            string name = board.board[i][j]->name;  
            if(name == "P") copy.board[i][j] = Helper::createPawn(board.board[i][j]->color, {i, j});
            else if(name == "R") copy.board[i][j] = Helper::createRook(board.board[i][j]->color, {i, j});
            else if(name == "N") copy.board[i][j] = Helper::createKnight(board.board[i][j]->color, {i, j});
            else if(name == "B") copy.board[i][j] = Helper::createBishop(board.board[i][j]->color, {i, j});
            else if(name == "Q") copy.board[i][j] = Helper::createQueen(board.board[i][j]->color, {i, j});
            else if(name == "K") copy.board[i][j] = Helper::createKing(board.board[i][j]->color, {i, j});
        }
    }

    copy.prepareMoves();
    return copy;
}

bool Helper::isDraw(Board& board){
    for(int i = 0;i<8;i++){
        for(int j = 0;j<8;j++){
            if(board.board[i][j] == nullptr)continue;
            if(board.board[i][j]->name != "K")return false;
        }
    }

    return true;
}

bool Helper::isStalemate(vector<pair<pair<int, int>, pair<pair<int, int>, int>>> moves){
    moves.resize(unique(moves.begin(), moves.end()) - moves.begin());
    
    if(moves.size()!=1)return false;
    if(moves.front().second.first.first == -1)return true;
    return false;
}

bool Helper::isBishopOrQueenAttackKing(Board& board, Color color, pair<int, int> kingPosition){
// Bishop and Queen
    int i = kingPosition.first;
    int j = kingPosition.second;

    // Up-right
    string validNames = "BQ";
    while(Helper::isEmptySquare(board, ++i, ++j));
    if(isInBoard(i, j)&&haveOpponentPiece(board, color, i, j)&&validNames.find(board.board[i][j]->name)!=string::npos) return true;

    // Down-right
    i = kingPosition.first;
    j = kingPosition.second;
    while(Helper::isEmptySquare(board, ++i, --j));
    if(isInBoard(i, j)&&haveOpponentPiece(board, color, i, j)&&validNames.find(board.board[i][j]->name)!=string::npos) return true;

    // Up-left
    i = kingPosition.first;
    j = kingPosition.second;
    while(Helper::isEmptySquare(board, --i, ++j));
    if(isInBoard(i, j)&&haveOpponentPiece(board, color, i, j)&&validNames.find(board.board[i][j]->name)!=string::npos) return true;


    // Down-left
    i = kingPosition.first;
    j = kingPosition.second;
    while(Helper::isEmptySquare(board, --i, --j));
    if(isInBoard(i, j)&&haveOpponentPiece(board, color, i, j)&&validNames.find(board.board[i][j]->name)!=string::npos) return true;

    return false;
}

bool Helper::isRookOrQueenAttackKing(Board& board, Color color, pair<int, int> kingPosition){
// Bishop and Queen
    int i = kingPosition.first;
    int j = kingPosition.second;

    // Up-right
    string validNames = "RQ";
    while(Helper::isEmptySquare(board, i, ++j));
    if(isInBoard(i, j)&&haveOpponentPiece(board, color, i, j)&&validNames.find(board.board[i][j]->name)!=string::npos) return true;

    // Down-right
    i = kingPosition.first;
    j = kingPosition.second;
    while(Helper::isEmptySquare(board, ++i, j));
    if(isInBoard(i, j)&&haveOpponentPiece(board, color, i, j)&&validNames.find(board.board[i][j]->name)!=string::npos) return true;

    // Up-left
    i = kingPosition.first;
    j = kingPosition.second;
    while(Helper::isEmptySquare(board, --i, j));
    if(isInBoard(i, j)&&haveOpponentPiece(board, color, i, j)&&validNames.find(board.board[i][j]->name)!=string::npos) return true;


    // Down-left
    i = kingPosition.first;
    j = kingPosition.second;
    while(Helper::isEmptySquare(board, i, --j));
    if(isInBoard(i, j)&&haveOpponentPiece(board, color, i, j)&&validNames.find(board.board[i][j]->name)!=string::npos) return true;

    return false;
}

bool Helper::isKnightAttackKing(Board& board, Color color, pair<int, int> kingPosition){
    int i = kingPosition.first;
    int j = kingPosition.second;

    // Up-right
    if(isInBoard(i+2, j+1)&&haveOpponentPiece(board, color, i+2, j+1)&&board.board[i+2][j+1]->name == "N") return true;
    // Up-left
    if(isInBoard(i+2, j-1)&&haveOpponentPiece(board, color, i+2, j-1)&&board.board[i+2][j-1]->name == "N") return true;
    // Down-right
    if(isInBoard(i-2, j+1)&&haveOpponentPiece(board, color, i-2, j+1)&&board.board[i-2][j+1]->name == "N") return true;
    // Down-left
    if(isInBoard(i-2, j-1)&&haveOpponentPiece(board, color, i-2, j-1)&&board.board[i-2][j-1]->name == "N") return true;
    // Up
    if(isInBoard(i+1, j+2)&&haveOpponentPiece(board, color, i+1, j+2)&&board.board[i+1][j+2]->name == "N") return true;
    // Down
    if(isInBoard(i-1, j+2)&&haveOpponentPiece(board, color, i-1, j+2)&&board.board[i-1][j+2]->name == "N") return true;
    // Left
    if(isInBoard(i+1, j-2)&&haveOpponentPiece(board, color, i+1, j-2)&&board.board[i+1][j-2]->name == "N") return true;
    // Right
    if(isInBoard(i-1, j-2)&&haveOpponentPiece(board, color, i-1, j-2)&&board.board[i-1][j-2]->name == "N") return true;

    return false;

}

bool Helper::isPawnAttackKing(Board& board, Color color, pair<int, int> kingPosition){
    int increment = -1;
    if(color == Color::BLACK)increment = 1;
    if(haveOpponentPiece(board, color, kingPosition.first + 1, kingPosition.second + increment)&&board.board[kingPosition.first+1][kingPosition.second + increment]->name == "P") return true;
    if(haveOpponentPiece(board, color, kingPosition.first - 1, kingPosition.second + increment)&&board.board[kingPosition.first-1][kingPosition.second + increment]->name == "P") return true;
    
    return false;
}
bool Helper::isThisMoveACheck(Board& board, Color color, pair<int, int> from, pair<int, int> to, pair<int, int> kingPosition){
    assert(isInBoard(from.first, from.second)&&isInBoard(to.first, to.second));
    auto fromPiece = board.board[from.first][from.second];
    auto toPiece = board.board[to.first][to.second];
    board.board[to.first][to.second] = fromPiece;
    board.board[from.first][from.second] = nullptr;

    bool check = isPawnAttackKing(board, color, kingPosition) || isBishopOrQueenAttackKing(board, color, kingPosition)
              || isRookOrQueenAttackKing(board, color, kingPosition) || isKnightAttackKing(board, color, kingPosition);

    // Undo this move
    board.board[from.first][from.second] = fromPiece;
    board.board[to.first][to.second] = toPiece;
    return check;
}

void Helper::generateMoves(Board& board, Color color, vector<pair<int, pair<pair<int, int>, pair<int, int>>>>& moves, int& size, int threadsCount, int depth, bool onlyTakes){
    pair<int, pair<pair<int, int>, pair<int, int>>> maxMove;
    maxMove.first = INT_MIN;

    if(isCheck(board, color)) onlyTakes = false;

    int total = 0;
    pair<int, int> whiteKingPosition, blackKingPosition;
    for(int i = 0;i<8;i++){
        for(int j = 0 ;j<8;j++){
            if(board.board[i][j] == nullptr) continue;
            total += board.board[i][j]->value;
            if(board.board[i][j]->name == "K"){
                if(board.board[i][j]->color == Color::WHITE) whiteKingPosition = {i, j};
                else blackKingPosition = {i, j};
            }
        }
    }

    for(int i = 0;i<8;i++){
        for(int j = 0;j<8;j++){
            if(board.board[i][j] == nullptr) continue;
            if(board.board[i][j]->color != color) continue;

            for(auto newPosition : board.board[i][j]->moves){

                if(!Helper::isValidMove(board, newPosition, color)) continue;
                bool isCheck = false;
                if(onlyTakes && depth <= Engine::maxDepth + 2) // Follow checks only for the first two moves after the full search
                    isCheck = isThisMoveACheck(board, (color==Color::WHITE)? Color::BLACK:Color::WHITE, {i, j}, newPosition, (color==Color::WHITE)?blackKingPosition:whiteKingPosition);
                if(onlyTakes && board.board[newPosition.first][newPosition.second] == nullptr && !isEnPassant(board, {i, j}, newPosition)) {
                    if(!isCheck) continue;
                }

                moves[size++] = {0, {{i, j}, newPosition}};

                if(board.board[newPosition.first][newPosition.second] == nullptr&&!isCheck) continue;
                if(!isCheck){
                    moves[size-1].first = max(1, board.board[newPosition.first][newPosition.second]->value - board.board[i][j]->value/10); // Cheap piece takes valuable piece first
                    maxMove = max(maxMove, moves[size - 1]);
                }else{
                    moves[size-1].first = 1000;
                    maxMove = max(maxMove, moves[size - 1]);
                }
            }
        }
    }

    if(!onlyTakes){
        if(board.canKingSideCasle(color)) moves[size++] = {1000, {{-1, -1}, {KING_SIDE_CASLE, -1}}};
        if(board.canQueenSideCasle(color)) moves[size++] = {1000, {{-1, -1}, {QUEEN_SIDE_CASLE, -1}}};
    }

    int temp = threadsCount - 1;
    while(!depth&&temp--&&maxMove.first !=  INT_MIN){
        moves[size++] = maxMove;
    }

    sort(moves.begin(), moves.begin()+size, greater<pair<int, pair<pair<int, int>, pair<int, int>>>>());

}

pair<pair<int, int>, pair<int, int>> Helper::decodeMove(string s){
    if(s == "o-o") return {{-1, -1},{KING_SIDE_CASLE, -1}};
    if(s == "o-o-o") return {{-1, -1},{QUEEN_SIDE_CASLE, -1}};
    return {{s[0]-'a', s[1]-'0'-1}, {s[2]-'a', s[3]-'0'-1}};
}
