 #pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/System.hpp>
#include <sstream>
#include <iomanip>
#include <iostream>
#include "Board.h"
using namespace std;
using namespace sf;

class Game {//lớp chính của game, chứa logic và giao diện của game
private:
    bool started, firstClick, win, showResult, paused, choosingDifficulty;
	const int CELL_SIZE = 48;//kích thước mỗi ô trên bảng
    float timeCounter;
    int elapsedTime,offsetX , offsetY, lastClickX, lastClickY;
    enum Difficulty { EASY, MEDIUM, HARD };
    Difficulty currentDifficulty = EASY;

    Board board;
    Font font;

    RectangleShape startBtn, restartBtn, outBtn, pauseBtn, easyBtn, mediumBtn, hardBtn;
    Text startText, restartText, outText, pauseText, easyText, mediumText, hardText;

    Texture bombTex, clockTex, flagTex, menuTex,diTex,pauseTex,winTex,loseTex;
    Sprite bombIcon, clockIcon, flagIcon, menuSprite,diSprite,pauseSprite,winSprite,loseSprite;
    SoundBuffer openBuf, flagBuf, firstBuf,winBuf,loseBuf,clickBuf,bombBuf;
	Music bgMusic;
	Sound openSound, flagSound, firstSound,winSound,loseSound,clickSound,bombSound;
    Clock deltaClock;
    Clock clickClock;
  
    const float DOUBLE_CLICK_TIME = 0.25f;
public:
	Game() {   //khởi tạo các biến và tải tài nguyên

         started = false;
         firstClick = true;
        win = false;
        showResult = false; 
        paused = false;
		choosingDifficulty = false;
        timeCounter = 0;
        elapsedTime = 0;
         offsetX = 0;
        offsetY = 0;
        lastClickX = -1, lastClickY = -1;
        font.loadFromFile("C:/Windows/Fonts/arial.ttf");
        menuTex.loadFromFile("assets/background.png");
        diTex.loadFromFile("assets/difficulty.png");
		pauseTex.loadFromFile("assets/pause.png");
        bombTex.loadFromFile("assets/bomb.png");
        clockTex.loadFromFile("assets/clock.png");
        flagTex.loadFromFile("assets/flag.png");
		winTex.loadFromFile("assets/win.png");
		loseTex.loadFromFile("assets/lose.png");
        openBuf.loadFromFile("assets/open.wav");
        flagBuf.loadFromFile("assets/flag.wav");
        firstBuf.loadFromFile("assets/first.wav");
		winBuf.loadFromFile("assets/win.wav");
		clickBuf.loadFromFile("assets/click.wav");
		loseBuf.loadFromFile("assets/lose.wav");
		bombBuf.loadFromFile("assets/bomb.wav");
		bgMusic.openFromFile("assets/bg_music.ogg");
        openSound.setBuffer(openBuf);
        flagSound.setBuffer(flagBuf);
        firstSound.setBuffer(firstBuf);
		winSound.setBuffer(winBuf);
		clickSound.setBuffer(clickBuf);
		loseSound.setBuffer(loseBuf);
		bombSound.setBuffer(bombBuf);
    
        
        // âm lượng
        openSound.setVolume(70);
        flagSound.setVolume(70);
        firstSound.setVolume(70);
		winSound.setVolume(70);
		clickSound.setVolume(70);
		loseSound.setVolume(70);
		bombSound.setVolume(70);
      
        bgMusic.setLoop(true);
        bgMusic.setVolume(10);
        bgMusic.play();

        menuSprite.setTexture(menuTex);
        diSprite.setTexture(diTex); 
        pauseSprite.setTexture(pauseTex);   
        bombIcon.setTexture(bombTex);
        clockIcon.setTexture(clockTex);
        flagIcon.setTexture(flagTex);
        winSprite.setTexture(winTex);
        loseSprite.setTexture(loseTex);
        float size = 40.f;
        bombIcon.setScale(size / bombTex.getSize().x, size / bombTex.getSize().y);
        clockIcon.setScale(size / clockTex.getSize().x, size / clockTex.getSize().y);
        flagIcon.setScale(size / flagTex.getSize().x,size / flagTex.getSize().y);
        menuSprite.setScale((float)VideoMode::getDesktopMode().width / menuTex.getSize().x,(float)VideoMode::getDesktopMode().height / menuTex.getSize().y);
		diSprite.setScale((float)VideoMode::getDesktopMode().width / diTex.getSize().x, (float)VideoMode::getDesktopMode().height / diTex.getSize().y);
        float targetW = 400.f;
        float scale =targetW / pauseTex.getSize().x;
		float targetW1 = 600.f;
		float scale1 = targetW1 / winTex.getSize().x;
        pauseSprite.setScale(scale, scale);
        winSprite.setScale(scale1, scale1);
		loseSprite.setScale(scale1, scale1);

        startBtn.setSize({ 400,80 });//kích thước nút START
        startBtn.setFillColor(Color::Transparent);
        startText.setFont(font);//font của chữ START
        startText.setString("START");//nội dung chữ START
        startText.setCharacterSize(40);//kích thước chữ START

        restartBtn.setSize({ 200,60 });
        restartBtn.setFillColor(Color(100, 200, 100));
        restartText.setFont(font);
        restartText.setString("RESTART");
        restartText.setCharacterSize(24);

        outBtn.setSize({ 400,80 });
        outBtn.setFillColor(Color::Transparent);
        outText.setFont(font);
        outText.setString("QUIT GAME");
        outText.setCharacterSize(40);

        pauseBtn.setSize({ 140, 50 });
        pauseBtn.setFillColor(Color(200, 200, 100));
        pauseText.setFont(font);
        pauseText.setString("PAUSE");
        pauseText.setCharacterSize(30);

        easyBtn.setSize({ 400, 80 });
        easyBtn.setFillColor(Color::Transparent);
        easyText.setFont(font);
        easyText.setString("EASY");
        easyText.setCharacterSize(40);

        mediumBtn.setSize({ 400, 80 });
        mediumBtn.setFillColor(Color::Transparent);
        mediumText.setFont(font);
        mediumText.setString("MEDIUM");
        mediumText.setCharacterSize(40);

        hardBtn.setSize({ 400, 80 });
        hardBtn.setFillColor(Color::Transparent);
        hardText.setFont(font);
        hardText.setString("HARD");
        hardText.setCharacterSize(40);
    }

    void centerText(Text& t, RectangleShape& b) {
        FloatRect r = t.getLocalBounds();

        t.setOrigin(r.left + r.width / 2,r.top + r.height / 2);

        t.setPosition(b.getPosition().x + b.getSize().x / 2,b.getPosition().y + b.getSize().y / 2);
    }
    string fmt(int x) {
        stringstream ss;
        ss << setw(3) << setfill('0') << x;
        return ss.str();
    }
    void setDifficulty(Difficulty d) {
        currentDifficulty = d;
        if (d == EASY)
            board = Board(10, 10, 10);
        else if (d == MEDIUM)
            board = Board(16, 16, 40);
        else if (d == HARD)
            board = Board(16, 30, 99);
        firstClick = true;
        showResult = false;
        timeCounter = 0;
        elapsedTime = 0;
        win = false;
        paused = false;
    }
    void reset() {
        setDifficulty(currentDifficulty);
    }
    void resetAll() {
        reset();
        started = false;
        choosingDifficulty = false; 
    }
    void run() {
        VideoMode mode = VideoMode::getDesktopMode();

        RenderWindow window;
        window.create(mode, "Minesweeper", Style::Fullscreen);
        while (window.isOpen()) {
            float dt = deltaClock.restart().asSeconds();
            Event e;
            while (window.pollEvent(e)) {
                if (e.type == Event::Closed)
                    window.close();
                if (e.type == Event::MouseButtonPressed) {
                    int mx = e.mouseButton.x;
                    int my = e.mouseButton.y;
                    //MENU CHÍNH
					if (!started && !choosingDifficulty) {//nếu chưa bắt đầu và không đang chọn độ khó thì xử lý click ở menu chính
						if (outBtn.getGlobalBounds().contains(mx, my)) {//nếu click vào nút QUIT GAME thì đóng cửa sổ
                            clickSound.play();
                            window.close();
						}   
						if (startBtn.getGlobalBounds().contains(mx, my)) {//nếu click vào nút START thì chuyển
                            clickSound.play();
                            choosingDifficulty = true; // sang chọn độ khó
                        }
                        continue;
                    }
                    //  MÀN CHỌN ĐỘ KHÓ
                    if (choosingDifficulty) {
                        if (easyBtn.getGlobalBounds().contains(mx, my)) {//nếu click vào nút EASY thì bắt đầu game với độ khó EASY
                            clickSound.play();
                            setDifficulty(EASY);
                            started = true;
                            choosingDifficulty = false;
                        }

                        if (mediumBtn.getGlobalBounds().contains(mx, my)) {
                            clickSound.play();
                            setDifficulty(MEDIUM);
                            started = true;
                            choosingDifficulty = false;
                        }

                        if (hardBtn.getGlobalBounds().contains(mx, my)) {
                            clickSound.play();
                            setDifficulty(HARD);
                            started = true;
                            choosingDifficulty = false;
                        }
                        continue;
                    }
                    // RESULT POPUP (ưu tiên cao nhất)
                    if (showResult) {//nếu đang hiển thị kết quả thắng thua thì xử lý click ở popup kết quả
                        if (restartBtn.getGlobalBounds().contains(mx, my)){//nếu click vào nút RESTART thì chơi lại
                            clickSound.play();
                            reset();
                    }
                        continue;
                    }
                    //PAUSE POPUP
                    if (paused) {
						if (startBtn.getGlobalBounds().contains(mx, my)) {//nếu click vào nút RESUME thì tiếp tục chơi
                            clickSound.play();
                            paused = false; // resume
                            pauseText.setString("PAUSE");
                        }
						else if (restartBtn.getGlobalBounds().contains(mx, my)) {//nếu click vào nút RESTART thì chơi lại
                            clickSound.play();
                            reset();
                        }
                        else if (outBtn.getGlobalBounds().contains(mx, my)) {
                            clickSound.play();
                            resetAll();
                        }
                        continue;
                    }
                    //  Nút PAUSE (khi đang chơi)
                    if (!paused && pauseBtn.getGlobalBounds().contains(mx, my)) {
                        clickSound.play();
                        paused = true;
                        continue;
                    }
                    // Click vào board
					if (mx < offsetX || my < offsetY ||//nếu click ngoài vùng board thì bỏ qua
                        mx >= offsetX + board.getCol() * CELL_SIZE ||
                        my >= offsetY + board.getRow() * CELL_SIZE)
                        continue;
                    int x = (mx - offsetX) / CELL_SIZE;
                    int y = (my - offsetY) / CELL_SIZE;
					if (e.mouseButton.button == Mouse::Left) {//nếu click trái
                        float dtClick = clickClock.getElapsedTime().asSeconds();//thời gian kể từ lần click trước
                        //kiểm tra nếu click vào cùng một ô và thời gian giữa hai click nhỏ hơn thời gian double click thì coi là double click
						bool isDoubleClick = (x == lastClickX && y == lastClickY && dtClick < DOUBLE_CLICK_TIME);//nếu click vào cùng một ô và thời gian giữa hai click nhỏ hơn thời gian double click thì coi là double click
                        clickClock.restart();//reset lại đồng hồ đếm thời gian giữa các click
                        lastClickX = x;
                        lastClickY = y;//
                        // DOUBLE CLICK THẬT
						if (isDoubleClick && board.grid[y][x].getIsRevealed()) {//nếu là double click và ô đó đã được mở
                            bool opened = false;

                            bool exploded = board.doubleClick(y, x, opened);

                            if (opened)
                                openSound.play();

							if (exploded) {//nếu double click làm nổ mìn thì thua
								bombSound.play();
                                sleep(milliseconds(500));
								loseSound.play();
                                win = false;
                                showResult = true;
                            }
                            // check WIN ngay sau double click
                            if (board.checkWin()) {
                                win = true;
                                showResult = true;
                                winSound.play();    
                            }
                            continue;
                        }
                        // 👉 click thường
                        if (board.grid[y][x].getHasFlag()) continue;
                        if (!board.grid[y][x].getHasFlag() &&
                            !board.grid[y][x].getIsRevealed()) {
                            if (firstClick) {
								board.placeMinesSafe(y, x);//đặt mìn trên bảng, đảm bảo vùng 3x3 quanh ô (y, x) không có mìn
                                board.calculateNumbers();
                                firstClick = false;
                                timeCounter = 0;
                                firstSound.play(); // chỉ phát âm first
                            }
                            else {
                                openSound.play(); // click thường
                            }

                            board.reveal(y, x);

							if (board.grid[y][x].getHasMine()) {//nếu click vào ô có mìn thì thua
                                bombSound.play();
								sleep(milliseconds(500));   
								loseSound.play();
                                win = false;
                                showResult = true;
                            }
                        }
                    }
                    if (e.mouseButton.button == Mouse::Right) {
                        if (!board.grid[y][x].getIsRevealed()) {
                            board.grid[y][x].setHasFlag(!board.grid[y][x].getHasFlag());
                            flagSound.play();
                        }
                    }
                    if (board.checkWin()) {
                        win = true;
                        showResult = true;
						winSound.play();
                    }
                }
            }
			if (started && !showResult && !firstClick && !paused) {//nếu đã bắt đầu, không đang hiển thị kết quả, không phải lần click đầu tiên và không đang tạm dừng thì cập nhật thời gian
                timeCounter += dt;
                elapsedTime = min(999, (int)timeCounter);
            }

            window.clear(Color(30, 30, 30));
            draw(window);
            window.display();
        }
    }

    void draw(RenderWindow& w) {

		int winW = w.getSize().x;//lấy kích thước cửa sổ
		int winH = w.getSize().y;//lấy kích thước cửa sổ
        
        //  MENU CHÍNH
        if (!started && !choosingDifficulty) {
            float centerX = winW / 2.f;
            float startY = winH * 0.63f;
            // START
            startBtn.setPosition(centerX - startBtn.getSize().x / 2, startY);
            centerText(startText, startBtn);   

            // QUIT
            outBtn.setPosition(centerX - outBtn.getSize().x / 2, startY + 128);
            centerText(outText, outBtn);       
        
            // SCREEN CHỌN ĐỘ KHÓ
            w.draw(menuSprite);		
            w.draw(startBtn);
            w.draw(startText);
            w.draw(outBtn);
            w.draw(outText);
            return;
        }
        if (choosingDifficulty) {

            float centerX = winW / 2.f;
            float startY = winH * 0.465f;

            w.draw(diSprite);

            easyBtn.setPosition(centerX - easyBtn.getSize().x / 2, startY);
            centerText(easyText, easyBtn);

            mediumBtn.setPosition(centerX - mediumBtn .getSize().x / 2, startY +150);
            centerText(mediumText, mediumBtn);

            hardBtn.setPosition(centerX - hardBtn.getSize().x / 2, startY + 310);
            centerText(hardText, hardBtn);

            w.draw(easyBtn);
            w.draw(easyText);

            w.draw(mediumBtn);
            w.draw(mediumText);

            w.draw(hardBtn);
            w.draw(hardText);
            return;
        }
        int gridW = board.getCol() * CELL_SIZE;
        int gridH = board.getRow() * CELL_SIZE;
        offsetX = (winW - gridW) / 2;
        offsetY = (winH - gridH) / 2;
       // GRID
        for (int r = 0; r < board.getRow(); r++) {
            for (int c = 0; c < board.getCol(); c++) {
                Cell& cur = board.grid[r][c];
                RectangleShape cell(Vector2f(CELL_SIZE, CELL_SIZE));
                cell.setPosition( offsetX + c * CELL_SIZE, offsetY + r * CELL_SIZE);

                // viền mềm
                cell.setOutlineThickness(-1);
                cell.setOutlineColor(Color(0, 0, 0, 20));
                // màu
                Color green1(170, 215, 81);
                Color green2(162, 209, 73);

                Color open1(229, 194, 159);
                Color open2(215, 184, 153);

                bool checker = (r + c) % 2 == 0;
                if (cur.getIsRevealed()) {
                    cell.setFillColor(checker ? open1 : open2);
                    if (cur.getHasMine())
                        cell.setFillColor(Color(220, 70, 70));
                }
                else {
                    cell.setFillColor(checker ? green1 : green2);
                }
                if (showResult && cur.getHasMine())
                    cell.setFillColor(Color(220, 70, 70));
                w.draw(cell);
                // FLAG
                if (cur.getHasFlag() && !cur.getIsRevealed()) {
                    flagIcon.setPosition( offsetX + c * CELL_SIZE +(CELL_SIZE - flagIcon.getGlobalBounds().width) / 2, offsetY + r * CELL_SIZE +  (CELL_SIZE - flagIcon.getGlobalBounds().height) / 2 );
                    w.draw(flagIcon);
                }
                // BOMB
                if (cur.getIsRevealed() && cur.getHasMine()) {
                    bombIcon.setPosition(offsetX + c * CELL_SIZE + (CELL_SIZE - bombIcon.getGlobalBounds().width) / 2, offsetY + r * CELL_SIZE + (CELL_SIZE - bombIcon.getGlobalBounds().height) / 2 );
                    w.draw(bombIcon);
                }
                // NUMBER
                if (cur.getIsRevealed() &&!cur.getHasMine() &&cur.getAdjacentMines() > 0) {
                    Text num( to_string(cur.getAdjacentMines()), font,28);
					switch (cur.getAdjacentMines()) {//đổi màu số tùy theo số lượng mìn xung quanh

                    case 1:
						num.setFillColor(Color(25, 118, 210));//màu số 1 xanh dương
                        break;
                    case 2:
						num.setFillColor(Color(56, 142, 60));//màu số 2 xanh lá
                        break;
                    case 3:
                        num.setFillColor(Color(211, 47, 47));
                        break;
                    case 4:
                        num.setFillColor(Color(123, 31, 162));
                        break;
                    case 5:
                        num.setFillColor(Color(255, 143, 0));
                        break;
                    default:
                        num.setFillColor(Color::Black);
                    }

					num.setStyle(Text::Bold);//số được in đậm để dễ nhìn
					FloatRect b = num.getLocalBounds();//lấy kích thước của text số để căn chỉnh
                    num.setOrigin( b.left + b.width / 2,b.top + b.height / 2 );
                    num.setPosition(offsetX + c * CELL_SIZE + CELL_SIZE / 2,offsetY + r * CELL_SIZE + CELL_SIZE / 2 - 2);
					w.draw(num);//vị trí text số được đặt ở giữa ô, có chỉnh nhẹ lên trên để cân đối với hình bomb khi có mìn
                }
            }
        }
        // PANEL TOP
        RectangleShape panel({ (float)winW, 80 });//tạo panel trên cùng
        panel.setFillColor(Color(50, 50, 50));//màu sắc panel
        panel.setPosition(0, 0);//đặt vị trí panel
        w.draw(panel);

		int left = board.getMine() - board.countFlags();//tính số mìn còn lại bằng cách lấy tổng số mìn trừ đi số cờ đã đặt
        if (left < 0) left = 0;

        bombIcon.setPosition(20, 15);//đặt vị trí biểu tượng bom
        w.draw(bombIcon);

        Text mine(fmt(left), font, 28);//tạo text hiển thị số mìn còn lại
        mine.setPosition(70, 20);
        mine.setFillColor(Color::White);
        w.draw(mine);

        clockIcon.setPosition(winW - 140, 25);//đặt vị trí biểu tượng đồng hồ
        w.draw(clockIcon);

        Text timer(fmt(elapsedTime), font, 28);//tạo text hiển thị thời gian
        timer.setPosition(winW - 80, 25);//đặt vị trí text thời gian
        timer.setFillColor(Color::White);
        w.draw(timer);

        pauseBtn.setPosition(w.getSize().x / 2 - pauseBtn.getSize().x / 2, 20);
        centerText(pauseText, pauseBtn);
        w.draw(pauseBtn);
        w.draw(pauseText);
        // POPUP
		if (showResult) {//nếu kết thúc game (thắng hoặc thua) thì hiển thị popup kết quả
            RectangleShape overlay(Vector2f(winW, winH));//tạo một hình chữ nhật phủ toàn bộ cửa sổ
            overlay.setFillColor(Color(0, 0, 0, 150));//màu sắc overlay khi kết thúc game
            w.draw(overlay);
            if (win) {
                FloatRect bounds = winSprite.getGlobalBounds();//lấy kích thước của ảnh win
                winSprite.setPosition(winW / 2.f - bounds.width/ 2.f, winH / 2.f - bounds.height / 2.f);//đặt vị trí ảnh win
                w.draw(winSprite);
                Text timeText("Time: " + fmt(elapsedTime), font, 35);//tạo text hiển thị thời gian chơi khi kết thúc game
                timeText.setFillColor(Color::Black);
                FloatRect tt = timeText.getLocalBounds();//
                timeText.setOrigin(tt.width / 2, tt.height / 2);//đặt gốc của text thời gian về giữa để dễ căn chỉnh
                timeText.setPosition(winW / 2, winH / 2 - 30);//đặt vị trí text thời gian ngay dưới ảnh win/lose
                w.draw(timeText);
            }
            else {
                FloatRect bounds = loseSprite.getGlobalBounds();//lấy kích thước của ảnh lose
                loseSprite.setPosition(winW / 2.f - bounds.width / 2.f , winH / 2.f - bounds.height / 2.f);//đặt vị trí ảnh lose
                w.draw(loseSprite);
            }
			restartBtn.setPosition(winW / 2 - 100, winH / 2 + 15);//đặt vị trí nút restart
            restartBtn.setFillColor(Color::Transparent);

            w.draw(restartBtn);        
        }
        if (paused && !showResult) {
            int winW = w.getSize().x;
            int winH = w.getSize().y;

            // ===== DARK OVERLAY =====
			RectangleShape overlay(Vector2f(winW, winH));//tạo một hình chữ nhật phủ toàn bộ cửa sổ
			overlay.setFillColor(Color(0, 0, 0, 170));//màu sắc overlay khi pause
            w.draw(overlay);

            // ===== PAUSE IMAGE =====
			FloatRect bounds = pauseSprite.getGlobalBounds();//lấy kích thước của ảnh pause

			pauseSprite.setPosition(winW / 2.f - bounds.width / 2.f, winH / 2.f - bounds.height / 2.f);//đặt vị trí
            w.draw(pauseSprite);
            // ===== CENTER =====
            float centerX = winW / 2.f;
            // chỉnh vị trí theo ảnh pause
            float startY = winH / 2.f - 110;
            // ================= RESUME =================
			startBtn.setSize({ 260, 75 });//kích thước nút resume
            startBtn.setFillColor(Color::Transparent);
			startBtn.setPosition(centerX - startBtn.getSize().x / 2, startY);//đặt vị trí nút resume                             
            w.draw(startBtn);        
            // ================= RESTART =================
            restartBtn.setSize({ 260, 75 });
            restartBtn.setFillColor(Color::Transparent);
            restartBtn.setPosition( centerX - restartBtn.getSize().x / 2,startY + 115 );                 
            w.draw(restartBtn);      
            // ================= MENU =================
            outBtn.setSize({ 260, 75 });
            outBtn.setFillColor(Color::Transparent);
            outBtn.setPosition(centerX - outBtn.getSize().x / 2, startY + 215);
            w.draw(outBtn);
            // ===== RESET TEXT SAU KHI DRAW =====          
            restartBtn.setSize({ 200,60 });
            restartBtn.setFillColor(Color(100, 200, 100));           
        }
    }
    
};