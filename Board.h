#pragma once
#include <vector>
#include <cstdlib>
#include <ctime>
#include "Cell.h"
using namespace std;
class Board {//lớp đại diện cho bảng game, chứa lưới ô và các phương thức liên quan đến logic của bảng
private:
    int row, col, mine;//số hàng, số cột, số mìn
public:
    int getRow() const { return row; };
    int getCol() const { return col; };
    int getMine() const { return mine; };
	void setRow(int row) { this->row = row; };
    void setCol(int col) { this->col = col; };
	void setMine(int mine) { this->mine = mine; };
	vector<vector<Cell>> grid; //lưới ô trên bảng
    Board() = default;
	Board(int r, int c, int m) : row(r), col(c), mine(m) {//khởi tạo bảng
	        grid.resize(row, vector<Cell>(col));//khởi tạo lưới ô
    }
	void placeMinesSafe(int safeR, int safeC) {//đặt mìn trên bảng, đảm bảo vùng 3x3 quanh ô (safeR, safeC) không có mìn
        int placed = 0;
        while (placed < mine) {
            int r = rand() % row;
            int c = rand() % col;

            // 🔥 bỏ qua vùng 3x3 quanh ô first click
            if (r >= safeR - 1 && r <= safeR + 1 && c >= safeC - 1 && c <= safeC + 1)
				continue;//nếu ô nằm trong vùng 3x3 quanh ô (safeR, safeC) thì bỏ qua

            if (grid[r][c].getHasMine())
				continue;//nếu ô đã có mìn thì bỏ qua

			grid[r][c].setHasMine(true) ;//đặt mìn ở ô (r, c)
            placed++;
        }
    }

	void calculateNumbers() {//tính số mìn xung quanh mỗi ô
		for (int r = 0; r < row; r++) {//duyệt từng hàng
			for (int c = 0; c < col; c++) {// duyệt từng cột
                if (grid[r][c].getHasMine()) continue;
				int count = 0;//đếm số mìn xung quanh ô (r, c)  
				for (int dr = -1; dr <= 1; dr++) {//duyệt hàng xung quanh (r-1, r, r+1)
					for (int dc = -1; dc <= 1; dc++) {//duyệt cột xung quanh (c-1, c, c+1)
						int nr = r + dr;//hàng mới
						int nc = c + dc;//cột mới

						if (nr >= 0 && nr < row && nc >= 0 && nc < col) {//kiểm tra nếu hàng mới và cột mới hợp lệ
							if (grid[nr][nc].getHasMine())//nếu ô (nr, nc) có mìn
                                count++;
                        }
                    }
                }
				grid[r][c].setAdjacentMines(count);//gán số mìn xung quanh cho ô (r, c)
            }
        }
    }
	int countFlags() {//đếm số cờ đã đặt trên bảng
        int cnt = 0;
        for (int r = 0; r < row; r++)
            for (int c = 0; c < col; c++)
                if (grid[r][c].getHasFlag())
                    cnt++;
        return cnt;
    }   
	void reveal(int r, int c) {//mở ô (r, c)
        if (r < 0 || r >= row || c < 0 || c >= col)
            return;

		Cell& cell = grid[r][c];//tham chiếu đến ô (r, c)

        if (cell.getIsRevealed() || cell.getHasFlag())
            return;

		cell.setIsRevealed(true);//đánh dấu ô đã được mở

		if (!cell.getHasMine() && cell.getAdjacentMines() == 0) {//nếu ô không có mìn và không có mìn xung quanh
            for (int dr = -1; dr <= 1; dr++)
                for (int dc = -1; dc <= 1; dc++)
					reveal(r + dr, c + dc);//đệ quy mở các ô xung quanh
        }
    }

	bool checkWin() {//kiểm tra nếu người chơi thắng (tất cả các ô không có mìn đã được mở)
        for (int r = 0; r < row; r++)
            for (int c = 0; c < col; c++)
				if (!grid[r][c].getHasMine() && !grid[r][c].getIsRevealed())//nếu có ô nào không có mìn mà chưa được mở
                    return false;
        return true;
    }
	bool doubleClick(int r, int c,bool &opened) {//logic double click: nếu số cờ xung quanh bằng số mìn xung quanh thì mở tất cả ô xung quanh
        Cell& cell = grid[r][c];
		opened = false;//biến để kiểm tra xem có ô nào được mở hay không
		if (!cell.getIsRevealed() || cell.getAdjacentMines() == 0)//nếu ô chưa được mở hoặc không có mìn xung quanh thì bỏ qua
            return false;

        int flagCount = 0;

        for (int dr = -1; dr <= 1; dr++)
            for (int dc = -1; dc <= 1; dc++) {
                int nr = r + dr;
                int nc = c + dc;

                if (nr >= 0 && nr < row && nc >= 0 && nc < col)
                    if (grid[nr][nc].getHasFlag())
                        flagCount++;
			}//đếm số cờ xung quanh ô (r, c)

        if (flagCount == cell.getAdjacentMines()) {
            for (int dr = -1; dr <= 1; dr++)
                for (int dc = -1; dc <= 1; dc++) {
                    int nr = r + dr;
                    int nc = c + dc;

                    if (nr >= 0 && nr < row && nc >= 0 && nc < col) {
                        if (!grid[nr][nc].getHasFlag()) {
                            if (!grid[nr][nc].getIsRevealed())
                                opened = true;
                            reveal(nr, nc);

                            // 💥 nổ
                            if (grid[nr][nc].getHasMine())
                                return true;
                        }
                    }
                }
		}//nếu số cờ xung quanh bằng số mìn xung quanh thì mở tất cả ô xung quanh, nếu có ô nào có mìn thì trả về true (nổ), ngược lại trả về false
        return false;
    }
    
};