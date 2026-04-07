#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <queue>
#include <stack>

using namespace std;


class LinesOfAction {
private:
	vector<vector<char>> board;
	int bWins, wWins;
	
	struct Move {
		int fromRow, fromCol, toRow, toCol;
	};

	struct Point {
		int row, col;
	};


public:
	LinesOfAction() : bWins(0), wWins(0) {
		setGamePieces();
		srand(time(0));
	}
	

	void gameBoard() const {
		cout << "   + - - - - - - - - +" << endl;

		for (int row = 0; row < 8; row++) {
			cout << (8 - row) << " | ";

			for (int col = 0; col < 8; col++) {
				cout << board[row][col] << " ";
			}
			cout << "|" << endl;  
		}

		cout << "  + - - - - - - - - +" << endl; 
		cout << "    a b c d e f g h" << endl; 
	}

	void setGamePieces() {
		board.assign(8, vector<char>(8, 'x'));

		for (int row = 1; row < 7; row++) {
			board[row][0] = 'b';
			board[row][7] = 'b';
		}

		for (int col = 1; col < 7; col++) {
			board[0][col] = 'w';
			board[7][col] = 'w';
		}
	}

	int countPieces(int row, int col, int dRow, int dCol) {
		int count = 0;

		int r = row;
		int c = col;

		//find all the pieces behind piece
		while (r >= 0 && r < 8 && c >= 0 && c < 8) {
			if (board[r][c] == 'w' || board[r][c] == 'b') {
				count++;
			}
			r += dRow;
			c += dCol;
		}

		//find all the pieces in front of piece
		r = row - dRow;
		c = col - dCol;
		while (r >= 0 && r < 8 && c >= 0 && c < 8) {
			if (board[r][c] == 'w' || board[r][c] == 'b') {
				count++;
			}
			r -= dRow;
			c -= dCol;
		}

		return count;
	}

	bool isMove(int fromRow, int fromCol, int toRow, int toCol, char player) {

		//check if players piece
		if (board[fromRow][fromCol] != player) {
			return false;
		}

		//check if attempted move is outside of the board 
		if (toRow < 0 || toRow >= 8 || toCol < 0 || toCol >= 8) {
			return false;
		}

		//check if move has other piece
		char opponent;
		if (player == 'b') {
			opponent = 'w';
		}
		else {
			opponent = 'b';
		}

		if (board[toRow][toCol] == player) {
			return false;
		}
		int dRow = toRow - fromRow;
		int dCol = toCol - fromCol;

		//figure out what direction to move
		int dirRow = 0, dirCol = 0;
		if (dRow > 0) {
			dirRow = 1;
		}
		else {
			if (dRow < 0) {
				dirRow = -1;
			}
		}

		if (dCol > 0) {
			dirCol = 1;
		}
		else {
			if (dCol < 0) {
				dirCol = -1;
			}
		}

		//diagonal moves
		if (dRow != 0 && dCol != 0) {
			int rowChange = dRow;
			int colChange = dCol;
			//if - make + 
			if (rowChange < 0) {
				rowChange = -rowChange;
			}
			if (colChange < 0) {
				rowChange = -rowChange;
			}
			
			if (rowChange != colChange) {
				return false; //diagonal moves row change MUST = col change
			}
		}
		
		//grab piece count + check if move distance matches piece count
		int pieceCount = countPieces(fromRow, fromCol, dirRow, dirCol);
		int posRow, posCol, distance;

			//row
			if (dRow >= 0) {
				posRow = dRow;
			}
			else {
				posRow = -dRow;
			}
		
			//column
			if (dCol >= 0) {
				posCol = dCol;
			}
			else {
				posCol = -dCol;
			}

			//distance
			if (posRow > posCol) {
				distance = posRow;
			}
			else {
				distance = posCol;
			}
			//check if move = pieceCount
			if (distance != pieceCount) {
				return false; 
			}

			//check path
			int r = fromRow + dirRow;
			int c = fromCol + dirCol;
			while (r != toRow || c != toCol) {
				if (board[r][c] == player) {
					return false; //cant move bc piece belongs to player
				}
				r += dirRow;
				c += dirCol;
			}

			//can move to position
			return true; 
	}

	bool isConnected(char player) {
		vector<Point> pieces;

		//find all player piece positions
		for (int i = 0; i < 8; i++) {
			for (int j = 0; j < 8; j++) {
				if (board[i][j] == player) {
					pieces.push_back({ i, j });
				}
			}
		}

		if (pieces.empty()) {
			return false;
		}
		if (pieces.size() == 1) {
			return true;
		}
		
		//bfs to see if pieces are connected
		bool visited[8][8];
		
		for (int i = 0; i < 8; i++) {
			for (int j = 0; j < 8; j++) {
				visited[i][j] = false;
			}
		}

		//start bfs from the first peice
		queue<Point> q;
		Point start = pieces[0];
		visited[start.row][start.col] = true;
		q.push(start);

		int count = 1;

		while (!q.empty()) {
			Point curr = q.front();
			q.pop();

			for (int dRow = -1; dRow <= 1; dRow++) {
				for (int dCol = -1; dCol <= 1; dCol++) {
					if (dRow != 0 || dCol != 0) {

						int nRow = curr.row + dRow;
						int nCol = curr.col + dCol;

						if (nRow >= 0 && nRow < 8 && nCol >= 0 && nCol < 8 &&
							board[nRow][nCol] == player && !visited[nRow][nCol]) {

							visited[nRow][nCol] = true;
							q.push({ nRow, nCol });
							count++;
						}
					}
				}
			}
		}

		//if all pieces are visited, they are connected
		return count == pieces.size();
	}

	void makeMove(const Move& m) {
		char piece = board[m.fromRow][m.fromCol];
		board[m.fromRow][m.fromCol] = 'x';
		board[m.toRow][m.toCol] = piece;
	}

	Move getMove(char player) {
		vector<Move> moves; //vector to store move

		//figure out directions
		//all possible directions
		int directions[8][2] = { {-1,-1}, {-1,0}, {-1,1}, {0,-1}, {0,1}, {1,-1}, {1,0}, {1,1} };

		//loop, find pieces, try all directions
		for (int row = 0; row < 8; row++) {
			for (int col = 0; col < 8; col++) { 
				if (board[row][col] == player) { 
					for (auto& dir : directions) {
						//calculations to make sure you can move (need to have same # of pieces)
						int dirRow = dir[0], dirCol = dir[1];
						int linePieceCount = countPieces(row, col, dirRow, dirCol);
						int toRow = row + dirRow * linePieceCount;
						int toCol = col + dirCol * linePieceCount;

						if (isMove(row, col, toRow, toCol, player)) {
							moves.push_back({ row, col, toRow, toCol }); //make move
						}
					}
				}
			}
		}

		if (moves.empty()) {
			return { -1, -1, -1, -1 }; //populates moves with bad values, ie n valid moves
		}

		//randomly valid move
		int move = rand() % moves.size();
		return moves[move];
	}

	bool userMove(char player) {
		char fromColChar, toColChar;
		int fromRowNum, toRowNum;
		int fromCol, fromRow, toCol, toRow;

		cout << "Which piece do you want to move? (type 'quit' to exit)" << endl;
		cout << "Enter column (a-h) or 'quit': ";

		string input;
		cin >> input;

		if (input == "quit") {
			return false;
		}

		fromColChar = input[0];

		cout << "Enter row (1-8): ";
		cin >> fromRowNum;

		cout << "Where do you want to move it?" << endl;
		cout << "Enter destination column (a-h): ";
		cin >> toColChar;

		cout << "Enter destination row (1-8): ";
		cin >> toRowNum;

		//convert to board indices
		fromCol = fromColChar - 'a';
		fromRow = 8 - fromRowNum;
		toCol = toColChar - 'a';
		toRow = 8 - toRowNum;

		//chjeck validation
		if (isMove(fromRow, fromCol, toRow, toCol, player)) {
			makeMove({ fromRow, fromCol, toRow, toCol });
			return true;
		}

		cout << "Invalid move! Try again.\n";
		return userMove(player);

	}
	
	void playRound() {
		char currPlayer, fromColChar, toColChar;
		int bPlayer, wPlayer;
		int fromRowNum, toRowNum;
		string winner;

		setGamePieces();

		do {
			cout << "Who moves next Black (b/B) or White (w/W)?";
			cin >> currPlayer;
			currPlayer = tolower(currPlayer);
		} while (currPlayer != 'b' && currPlayer != 'w');

		cout << "Who plays Black? (1 for Human, 2 for Computer)";
		cin >> bPlayer;

		cout << "Who plays White? (1 for Human, 2 for Computer)";
		cin >> wPlayer;
		
		bool roundEnd = false;

		while (!roundEnd) {
			
			gameBoard();

			if (currPlayer == 'w') {
				cout << "White's Turn" << endl;
			}
			else {
				cout << "Black's Turn" << endl;
			}

			//check if its human or comp playing
			bool isHuman;
			if (currPlayer == 'b') {
				if (bPlayer == 1) {
					isHuman = true;
				}
				else {
					isHuman = false;
				}
			}
			else {
				if (wPlayer == 1) {
					isHuman = true;
				}
				else {
					isHuman = false;
				}
			}
			if (isHuman) {
				if (!userMove(currPlayer)) { //"quit" is entered
					cout << "Player has quit.";
					return;
				}
			}
			else {
				cout << "Computer is moving..." << endl;
				Move m = getMove(currPlayer);
				if (m.fromRow == -1) {
					cout << "No valid moves!";
					roundEnd = true;
				}
				makeMove(m);

				//change to row/col notation
				fromColChar = 'a' + m.fromCol;
				toColChar = 'a' + m.toCol;
				fromRowNum = 8 - m.fromRow;
				toRowNum = 8 - m.toRow;

				cout << "Computer moved: " << fromColChar << (8 - m.fromCol)
					<< " to " << toColChar << (8 - m.toRow) << endl;
			}
			//check win-con
			if (isConnected(currPlayer)) {
				gameBoard();
				if (currPlayer == 'b') {
					winner = "Black";
					bWins++;
				}
				else {
					winner = "White";
					wWins++;
				}
				cout << winner << " wins this round!" << endl;
				roundEnd = true;
			}
			//switch currPlayer
			if (currPlayer == 'b') {
				currPlayer = 'w';
			}
			else {
				currPlayer = 'b';
			}
		}
	}

	void playTournament() {
		char input;
		
		do {
			cout << "Would you like to play again (y/n)?:";
			cin >> input; 
				input = tolower(input);

			if (input == 'y') {
				playRound();
			}

		} while (input == 'y');

		cout << "Results:" << endl;
		cout << "Black wins: " << bWins << endl;
		cout << "White wins: " << wWins << endl;

		if (bWins > wWins) {
			cout << "Black Wins!" << endl;
		}
		else {
			if (bWins == wWins) {
				cout << "Its a tie!" << endl;
			}
			else {
				cout << "White wins!" << endl;
			}
		}
	}
};

int main() {
	LinesOfAction game;

	cout << "Welcome to Lines of Action!" << endl;

	game.playTournament();

	cout << "Thanks for playing!" << endl;
	
	return 0;
}