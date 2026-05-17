#pragma once

class Cell {//lớp đại diện cho một ô trên bảng
private:
	bool hasMine;//có mìn hay không
	bool isRevealed;//đã được mở hay chưa
	bool hasFlag ;//đánh dấu cờ hay không
	int adjacentMines ;//số mìn xung quanh
public:
	Cell() {
		hasFlag = false;
		isRevealed = false;
		hasMine = false;
		adjacentMines = 0;
	}
	bool getHasMine() const { return hasMine; }
	bool getIsRevealed() const { return isRevealed; }
	bool getHasFlag() const { return hasFlag; }
	int getAdjacentMines() const { return adjacentMines; }
	void setHasMine(bool hasMine) { this->hasMine = hasMine; }
	void setIsRevealed(bool isRevealed) { this->isRevealed = isRevealed; }
	void setHasFlag(bool hasFlag) { this->hasFlag = hasFlag; }
	void setAdjacentMines(int adjacentMines) { this->adjacentMines = adjacentMines; }
};