/*
可以考虑添加更多趣味道具、穿墙、加速减速等等，
更重要的是程序的结构设计不能有太多冗余、重复的代码、要使用函数、类等方法实现代码的复用，
还有界面和游戏逻辑的解耦合，就是换一种图形库，也能很好的利用原有的游戏逻辑
EasyX
*/

/*
class道具（加速减速，闪现，技能键，护盾……
墙壁？随机生成？
排行榜，记录成绩……
*/

//实现功能：
//1.最右端传送（简单）^^^
//2.！！！蛇身蛇头蛇尾，转弯处？画图？？ ^^^
//4.生成道具，护盾
//5.地图，有不同wall
//7.计时器，指定时间后道具/果实消失 ^^^
//8.图形界面，排行榜

//分离,解耦合!!
//如果未来客户要换一个图形库,你的代码怎么复用??
//game游戏逻辑和images图形分离
//你要写一个道具类 ^^^，还是苹果类，金苹果类，加速类……？

//下一步				计分板 ^^^
//下下下一步			金苹果的加入：^^^
//						吃六个苹果生成金苹果 ^^^ ，在sweet moment吃到金苹果下一次变为吃三个苹果就生成金苹果 ^^^
//							仿照高中诺基亚的逻辑，倒计时6秒，加分递减，sweet moment: 5 ^^^
//							加一个进度条，可以倒计时 ^^^
//下下一步			menu界面 ^^^ ，再来一局的重置 ^^^ ， 鼠标控制的加入 ^^^，难度选择 ^^^
//下下下下一步		menu排行榜、存档
//下下下下下一步		声音控制功能
//下下下下下下一步	不同地图

/*
	2025/11/13 修复了调试后无法移动的bug 
	不知道哪里有问题，好几次蛇突然不动了 
	莫名其妙的bug(*_*)(*_*)(*_*)(*_*)(*_*)(*_*)
	给你👻辣，给你上香
	好像好久没出现了？ 2025/11/7
	知道为什么解决了，因为调试时sleeptime是负数 2025/11/13
*/

/*-------------------------------------------------------------------------------------------------
				***								***								***
				|||								|||								|||
				|||								|||								|||
				|||								|||								|||
			———————————						———————————						———————————
			\		  /						\		  /						\		  /
			 \_______/						 \_______/						 \_______/
-------------------------------------------------------------------------------------------------*/

#include <iostream>
#include <easyx.h>
#include <time.h>
#include <vector>
#include <Windows.h>
#include "Button.h"
#include "Item.h"
#include "SnakeImg.h"
#include "Keyboard.h"
#include "Music.h"
#include "Snake.h"
#include "Tools.h"

#define BKCOLOR 0xF0FFF0	//背景颜色
#define BOARDCOLOR 0x66B2FF	//计分板颜色
#define LINECOLOR 0x0066CC	//计分板边框颜色
#define TEXTCOLOR 0x003366	//字体颜色

#define TICK_EASY 250		//简单模式帧时长250ms
#define TICK_NORM 160		//普通模式帧时长160ms
#define TICK_HARD 100		//困难模式帧时长100ms
#define TICK_HELL 85		//地狱模式帧时长85ms

#define POINT_APPLE 1		//苹果分值
#define POINT_GOLDAPPLE 26	//金苹果分值

IMAGE titleImg;
IMAGE button, button_pressed;
IMAGE lbutton, lbutton_pressed, rbutton, rbutton_pressed;
IMAGE back, back_pressed, sbutton, sbutton_pressed;
IMAGE soundOn, soundOff;
IMAGE appleImg, goldappleImg;
IMAGE pauseImg, barImg, wallImg, tempImg;
IMAGE sHeadW, sHeadA, sHeadS, sHeadD;//蛇头
IMAGE sBodyAD, sBodyWS;//蛇身
IMAGE sTurnUL, sTurnDR, sTurnDL, sTurnUR;//蛇弯
IMAGE sTailW, sTailA, sTailS, sTailD;//蛇尾
LOGFONT textFont_menu, textFont_game, scoreFont;

SnakeImg head(&sHeadW, &sHeadA, &sHeadS, &sHeadD);		//蛇头蛇身蛇弯蛇尾全部大一统！！！ 2025/11/17
SnakeImg bodyW(&sBodyWS, &sTurnDL, nullptr, &sTurnDR);
SnakeImg bodyA(&sTurnUR, &sBodyAD, &sTurnDR, nullptr);
SnakeImg bodyS(nullptr, &sTurnUL, &sBodyWS, &sTurnUR);
SnakeImg bodyD(&sTurnUL, nullptr, &sTurnDL, &sBodyAD);
SnakeImg tail(&sTailW, &sTailA, &sTailS, &sTailD);

int loadImage();
int loadFont();
int resourceCheck();
void init(int x, int y);

void Menu();
void title_dislay();
void setfont_menu();

void Level(LevelState&);

void Rank();

void Sound();

int Game(LevelState);
void snake_display(const std::vector<Coordinate>);
void bar_display(int t);
void setfont_game();
void setfont_score();

void Gameover();


Keyboard keyboard;
Music music;
SceneState scene_state = SceneState::MENU;
int main()
{
	if (resourceCheck())
	{
		std::cerr << "资源文件错误！ERROR_RESOURECES!\n";
		system("pause");
		return 1;
	}
	LevelState level_state = LevelState::HARD;
	init(MENUX, MENUY);
	while (true)
	{
		int score = 0;//未来排行榜
		switch (scene_state)
		{
		case(SceneState::MENU):
			Menu(); 
			break;
		case(SceneState::LEVEL):
			Level(level_state);
			break;
		case(SceneState::GAME):
			init(GAMEX, GAMEY + BOARD);
			while(scene_state == SceneState::GAME)
			{
				score = Game(level_state);
				if(score == -1)
				{
					break;
				}
				Gameover();
			}
			init(MENUX, MENUY);
			break;
		case(SceneState::RANK):
			break;
		case(SceneState::EXIT):
			return 0;
		}
		Sleep(TICK_NORM);//很关键，留下缓冲时间
	}
}


int loadImage()
{
	if (0
		+ loadimage(&titleImg, _T("./Resource/Images/title.png"))
		+ loadimage(&button, _T("./Resource/Images/button.png"))
		+ loadimage(&button_pressed, _T("./Resource/Images/button_pressed.png"))
		+ loadimage(&lbutton, _T("./Resource/Images/button_left.png"))
		+ loadimage(&lbutton_pressed, _T("./Resource/Images/button_left_pressed.png"))
		+ loadimage(&rbutton, _T("./Resource/Images/button_right.png"))
		+ loadimage(&rbutton_pressed, _T("./Resource/Images/button_right_pressed.png"))
		+ loadimage(&back, _T("./Resource/Images/back.png"))
		+ loadimage(&back_pressed, _T("./Resource/Images/back_pressed.png"))
		+ loadimage(&sbutton, _T("./Resource/Images/sbutton.png"))
		+ loadimage(&sbutton_pressed, _T("./Resource/Images/sbutton_pressed.png"))
		+ loadimage(&soundOn, _T("./Resource/Images/sound_on.png"))
		+ loadimage(&soundOff, _T("./Resource/Images/sound_off.png"))
		+ loadimage(&appleImg, _T("./Resource/Images/apple.png"))
		+ loadimage(&goldappleImg, _T("./Resource/Images/goldapple.png"))
		+ loadimage(&pauseImg, _T("./Resource/Images/pause.png"))
		+ loadimage(&barImg, _T("./Resource/Images/bar.png"))
		+ loadimage(&wallImg, _T("./Resource/Images/wall.png"))
		+ loadimage(&sHeadW, _T("./Resource/Images/snake_head_w.png"))
		+ loadimage(&sHeadA, _T("./Resource/Images/snake_head_a.png"))
		+ loadimage(&sHeadS, _T("./Resource/Images/snake_head_s.png"))
		+ loadimage(&sHeadD, _T("./Resource/Images/snake_head_d.png"))
		+ loadimage(&sBodyAD, _T("./Resource/Images/snake_body_ad.png"))
		+ loadimage(&sBodyWS, _T("./Resource/Images/snake_body_ws.png"))
		+ loadimage(&sTurnUL, _T("./Resource/Images/snake_turn_ul.png"))
		+ loadimage(&sTurnDR, _T("./Resource/Images/snake_turn_dr.png"))
		+ loadimage(&sTurnDL, _T("./Resource/Images/snake_turn_dl.png"))
		+ loadimage(&sTurnUR, _T("./Resource/Images/snake_turn_ur.png"))
		+ loadimage(&sTailW, _T("./Resource/Images/snake_tail_w.png"))
		+ loadimage(&sTailA, _T("./Resource/Images/snake_tail_a.png"))
		+ loadimage(&sTailS, _T("./Resource/Images/snake_tail_s.png"))
		+ loadimage(&sTailD, _T("./Resource/Images/snake_tail_d.png")) == 0)
	{
		return 0;
	}
	else
	{
		std::cerr << "Image Resources ERROR!\n";
		return 1;
	}
}
int loadFont()
{
	LPCSTR ROG_Fonts_Path = "./Resource/ROG_Fonts.otf";
	int addFontResult = AddFontResourceExA(ROG_Fonts_Path, FR_PRIVATE, 0);
	if (addFontResult > 0)
	{
		SendMessage(HWND_BROADCAST, WM_FONTCHANGE, 0, 0);
		return 0;
	}
	else
	{
		std::cerr << "Font Resource ERROR!\n";
		return 1;
	}
}
int resourceCheck()
{
	return loadImage()  + loadFont() + music.loadMusic();
}
void init(int x, int y)
{
	initgraph(x * UNIT * RATIO, y * UNIT * RATIO, EX_NOCLOSE );
	setaspectratio(RATIO, RATIO);//10x10->25*25
	setbkcolor(BKCOLOR);
	setbkmode(TRANSPARENT);
	cleardevice();
}


void Menu()
{
	//Initialize
	music.menu();
	setfont_menu();
	TCHAR signature[] = "By ZKaishung.";

	MenuState menu_state = MenuState::PLAY;
	TCHAR text_play[] = "PLAY";
	Button btn_menu_play(&button, &button_pressed, MENUX / 2 - 7, MENUY / 2 + 0.5);
	TCHAR text_level[] = "LEVEL";
	Button btn_menu_level(&button, &button_pressed, MENUX / 2 - 6.1, MENUY / 2 + 2.8);
	TCHAR text_rank[] = "RANK";
	Button btn_menu_rank(&button, &button_pressed, MENUX / 2 - 4.5, MENUY / 2 + 5.1);
	TCHAR text_exit[] = "EXIT";
	Button btn_menu_exit(&button, &button_pressed, MENUX / 2 -1.8, MENUY / 2 + 7.4);
	//Button btn_menu_exit(&button, &button_pressed, MENUX / 2, MENUY / 2 + 7);
	//Button btn_menu_play(&button, &button_pressed, MENUX / 2, MENUY / 2 + 2);
	//Button btn_menu_level(&button, &button_pressed, MENUX / 2, MENUY / 2 + 4.5);

	while (true)
	{
		BeginBatchDraw();
		cleardevice();
		//Get Mouse event
		ExMessage msg;
		peekmessage(&msg);
		//Mouse event
		btn_menu_play.check(&msg);
		btn_menu_level.check(&msg);
		btn_menu_rank.check(&msg);
		btn_menu_exit.check(&msg);
		if (btn_menu_play.isPressed) { menu_state = MenuState::PLAY; }
		if (btn_menu_level.isPressed) { menu_state = MenuState::LEVEL; }
		if (btn_menu_rank.isPressed) { menu_state = MenuState::RANK; }
		if (btn_menu_exit.isPressed) { menu_state = MenuState::EXIT; }
		//Keyboard event
		if (menu_state == MenuState::EXIT && keyboard.escape()) { btn_menu_exit.isClicked = true; }
		keyboard.menu(menu_state);
		if (keyboard.enter()) {
			switch (menu_state) {
			case(MenuState::PLAY):btn_menu_play.isClicked = true; break;
			case(MenuState::LEVEL):btn_menu_level.isClicked = true; break;
			case(MenuState::RANK):btn_menu_rank.isClicked = true; break;
			case(MenuState::EXIT):btn_menu_exit.isClicked = true; break;
			}
		}
		//Clicked
		if (btn_menu_play.isClicked) { scene_state = SceneState::GAME; return; }
		if (btn_menu_level.isClicked) { scene_state = SceneState::LEVEL; return; }
		if (btn_menu_rank.isClicked) { scene_state = SceneState::RANK; return; }
		if (btn_menu_exit.isClicked) { scene_state = SceneState::EXIT; return; }
		switch (menu_state) {
		case(MenuState::PLAY):btn_menu_play.isPressed = true; btn_menu_play.isOn = true; break;
		case(MenuState::LEVEL):btn_menu_level.isPressed = true; btn_menu_level.isOn = true; break;
		case(MenuState::RANK):btn_menu_rank.isPressed = true; btn_menu_rank.isOn = true; break;
		case(MenuState::EXIT):btn_menu_exit.isPressed = true; btn_menu_exit.isOn = true; break;
		}//如果没有上述switch语句，按键只受鼠标位置影响，等于可以砍掉键盘，纯鼠标
		//Image
		//signature
		settextcolor(BLACK);
		settextstyle(&textFont_menu);
		outtextxy(MENUX * UNIT- textwidth(signature), MENUY * UNIT - textheight(signature), signature);
		//button
		btn_menu_play.display(text_play);
		btn_menu_level.display(text_level);
		btn_menu_rank.display(text_rank);
		btn_menu_exit.display(text_exit);
		//title
		title_dislay();
		EndBatchDraw();
		flushmessage();
		Sleep(TICK_NORM);
	}
}
void title_dislay()
{
	double deltaY = clock() / 300 % 10;//?
	deltaY < 5 ? deltaY = deltaY - 2.5 : deltaY = 7.5 - deltaY;
	putimage_alpha_c(MENUX / 2, 6 + deltaY / UNIT, &titleImg);
}
void setfont_menu()
{
	textFont_menu.lfHeight = 12;
	textFont_menu.lfWeight = FW_BOLD;
	textFont_menu.lfQuality = PROOF_QUALITY;
	_tcscpy_s(textFont_menu.lfFaceName, _T("Courier New"));
}


void Level(LevelState& out_level_state)
{
	//Initialize
	TCHAR nulltchar[] = "";
	Button btn_esc(&back, &back_pressed, 1, 1);
	TCHAR text_easy[] = "EASY";
	Button btn_level_easy(&button, &button_pressed, MENUX / 2, MENUY / 2 - 4.5);
	TCHAR text_norm[] = "NORM";
	Button btn_level_norm(&button, &button_pressed, MENUX / 2, MENUY / 2 - 1.5);
	TCHAR text_hard[] = "HARD";
	Button btn_level_hard(&button, &button_pressed, MENUX / 2, MENUY / 2 + 1.5);
	TCHAR text_hell[] = "HELL";
	Button btn_level_hell(&button, &button_pressed, MENUX / 2, MENUY / 2 + 4.5);

	LevelState level_state = out_level_state;
	while (true)
	{
		BeginBatchDraw();
		cleardevice();
		//Get Mouse event
		ExMessage msg;
		peekmessage(&msg);
		//Mouse event
		btn_esc.check(&msg);
		btn_level_easy.check(&msg);
		btn_level_norm.check(&msg);
		btn_level_hard.check(&msg);
		btn_level_hell.check(&msg);
		if (btn_level_easy.isPressed) { level_state = LevelState::EASY; }
		if (btn_level_norm.isPressed) { level_state = LevelState::NORM; }
		if (btn_level_hard.isPressed) { level_state = LevelState::HARD; }
		if (btn_level_hell.isPressed) { level_state = LevelState::HELL; }
		//Keyboard event
		if (keyboard.escape()) { scene_state = SceneState::MENU; return; }
		keyboard.level(level_state);
		if (keyboard.enter()) {
			switch (level_state) {
			case(LevelState::EASY):btn_level_easy.isClicked = true; break;
			case(LevelState::NORM):btn_level_norm.isClicked = true; break;
			case(LevelState::HARD):btn_level_hard.isClicked = true; break;
			case(LevelState::HELL):btn_level_hell.isClicked = true; break;
			}
		}
		//Clicked
		if (btn_esc.isClicked ||
			btn_level_easy.isClicked || btn_level_norm.isClicked ||
			btn_level_hard.isClicked || btn_level_hell.isClicked)
		{
			out_level_state = level_state;
			scene_state = SceneState::MENU; 
			return;
		}
		switch (level_state) {
		case(LevelState::EASY):btn_level_easy.isPressed = true; btn_level_easy.isOn = true; break;
		case(LevelState::NORM):btn_level_norm.isPressed = true; btn_level_norm.isOn = true; break;
		case(LevelState::HARD):btn_level_hard.isPressed = true; btn_level_hard.isOn = true; break;
		case(LevelState::HELL):btn_level_hell.isPressed = true; btn_level_hell.isOn = true; break;
		}//如果没有上述switch语句，按键只受鼠标位置影响，等于可以砍掉键盘，纯鼠标
		//Image		
		//title
		title_dislay();
		//button
		btn_esc.display(nulltchar);
		btn_level_easy.display(text_easy);
		btn_level_norm.display(text_norm);
		btn_level_hard.display(text_hard);
		btn_level_hell.display(text_hell);
		EndBatchDraw();
		flushmessage();
		Sleep(TICK_NORM);
	}
}

void Rank()
{
	TCHAR nulltchar[] = "";
	Button btn_esc(&back, &back_pressed, 1, 1);
	while (true)
	{
		//Get Mouse event
		ExMessage msg;
		peekmessage(&msg);
		//Mouse event
		btn_esc.check(&msg);
		if (btn_esc.isClicked || keyboard.escape()) 
		{
			scene_state = SceneState::MENU;
			return;
		}
		btn_esc.display(nulltchar);
		Sleep(TICK_NORM);
	}
}


void Sound()
{
	//Button btn_sound_music(&soundOn, &soundOff, MENUX / 2, 11);
	//Button btn_sound_effect(&soundOn, &soundOff, MENUX / 2, 11);
}


int Game(LevelState level_state)
{
	//Initialize
	//Init board
	setfillcolor(BOARDCOLOR);
	setlinecolor(LINECOLOR);
	setlinestyle(PS_DASH);
	//Init font
	setfont_game();
	setfont_score();
	TCHAR textScore[] = _T("Score:");

	Item apple		(GAMEX, GAMEY, &appleImg);
	Item goldapple	(GAMEX, GAMEY, &goldappleImg);
	music.menuStop();
	music.game();
	Snake snake(GAMEX, GAMEY);

	int score = 0;
	int tick = TICK_HARD;
	clock_t goldapple_start = 0;
	switch (level_state)
	{
	case(LevelState::EASY):tick = TICK_EASY; break;
	case(LevelState::NORM):tick = TICK_NORM; break;
	case(LevelState::HARD):tick = TICK_HARD; break;
	case(LevelState::HELL):tick = TICK_HELL; break;
	default:break;
	}
	while (true)
	{
		//Frametime Control
		clock_t frame_start = clock();
		//Pause && Exit
		if (keyboard.space() || keyboard.escape())
		{
			putimage_alpha_c(GAMEX / 2, (GAMEY + BOARD) / 2, &pauseImg);
			music.click();
			Sleep(TICK_EASY);
			music.gamePause();
			while (true)
			{
				Sleep(TICK_EASY);
				if (keyboard.space())
				{
					music.click();
					Sleep(TICK_EASY);
					flushmessage();
					break;//Resume Game
				}
				if (keyboard.escape())
				{
					music.gameStop();
					scene_state = SceneState::MENU;
					return -1;//Back to Menu, NO Score
				}
			}
			music.gameResume();
			frame_start = clock();
		}
		//Snake Movement Control
		char dir = snake.coord().at(0).Dir;	
		/*我真是天才
		先定义为上一个dir，有修改就改了，没修改按原来
		省去了再写一个读取Dir[0]的函数*/
		keyboard.move(dir);
		//Update SnakeHead Coordinate
		snake.snakeHeadNextTick(dir);
		//Death Check
		if (snake.death())
		{
			getimage(&tempImg, 0, 0, GAMEX * UNIT, (BOARD + GAMEY) * UNIT);
			music.death();
			music.gameStop();
			//scene_state = SceneState::GAMEOVER;
			return score;
		}
		//Goldapple Timeout Check
		int goldapple_time = clock() - goldapple_start;
		if (goldapple_time > TIME_TOTAL)
		{
			goldapple.exist = false;
			goldapple.reset();
		}
		//Check If Eat Apple and Goldapple && Snake Grow
		if (snake.eatApple(apple.get_x(), apple.get_y()))
		{
			music.eat();
			score += POINT_APPLE;
			apple.counter += 1;
			apple.reset();
		}
		else if (goldapple.exist && snake.eatGoldApple(goldapple.get_x(), goldapple.get_y()))
		{
			music.bell();
			music.eat();
			score += POINT_GOLDAPPLE * (TIME_TOTAL - goldapple_time) / TIME_TOTAL;
			if (goldapple_time / 1000 == 1)
			{
				music.bell();
				apple.counter += 3;
			}
			goldapple.reset();
		}
		//Snake Move
		snake.move();
		//Create Apple and Goldapple
		if (!apple.exist)
		{
			apple.create(snake.coord(), goldapple.get_x(), goldapple.get_y());
			apple.exist = true;
			if (apple.counter % 6 == 0 && !goldapple.exist && apple.counter != 0)
			{
				goldapple.create(snake.coord(), apple.get_x(), apple.get_y());
				goldapple.exist = true;
				goldapple_start = clock();
			}
		}
		//Image
		BeginBatchDraw();
		cleardevice(); 
		fillrectangle(0, 0, GAMEX * UNIT, BOARD * UNIT);//board
		//text
		settextcolor(TEXTCOLOR);
		settextstyle(&textFont_game);
		outtextxy(0, 0, textScore);
		//score
		TCHAR Score[4];
		_stprintf_s(Score, _T("%d"), score);
		settextstyle(&scoreFont);
		outtextxy(7.5 * UNIT, -3, Score);
		snake_display(snake.coord());			//snake
		apple.display();						//apple
		if (goldapple.exist)
		{
			bar_display(goldapple_time);
			goldapple.display();				//goldapple
		}
		EndBatchDraw();
		flushmessage();
		//Frametime Control
		clock_t frame_time = clock() - frame_start;
		if (tick - frame_time > 0)
			Sleep(tick - frame_time);
	}
}
void snake_display(const std::vector<Coordinate> coord)
{
	head.display(coord.begin()->X, coord.begin()->Y, coord.begin()->Dir);
	if (coord.size() > 2)
	{
		for (auto it = coord.begin() + 1; it != coord.end() - 1; ++it)
		{
			switch (it->Dir)
			{
			case('w'):bodyW.display(it->X, it->Y, (it - 1)->Dir); break;
			case('a'):bodyA.display(it->X, it->Y, (it - 1)->Dir); break;
			case('s'):bodyS.display(it->X, it->Y, (it - 1)->Dir); break;
			case('d'):bodyD.display(it->X, it->Y, (it - 1)->Dir); break;
			}
		}
	}
	tail.display((coord.end() - 1)->X, (coord.end() - 1)->Y, (coord.end() - 2)->Dir);
}
void bar_display(int t)
{
	int w = barImg.getwidth();
	int h = barImg.getheight();
	AlphaBlend(GetImageHDC(NULL), (GAMEX * UNIT - w) / 2, BOARD * UNIT, w * (TIME_TOTAL - t) / TIME_TOTAL, h,
		GetImageHDC(&barImg), 0, 0, w * (TIME_TOTAL - t) / TIME_TOTAL, h, { AC_SRC_OVER,0,255,AC_SRC_ALPHA });
}
void setfont_game()
{
	textFont_game.lfHeight = 24;
	textFont_game.lfWeight = FW_BOLD;
	textFont_game.lfQuality = PROOF_QUALITY;
	_tcscpy_s(textFont_game.lfFaceName, _T("Courier New"));
}
void setfont_score()
{
	scoreFont.lfHeight = 25;
	scoreFont.lfWeight = FW_BOLD;
	scoreFont.lfQuality = PROOF_QUALITY;
	_tcscpy_s(scoreFont.lfFaceName, _T("ROG Fonts"));
}


void Gameover()
{
	OverState over_state = OverState::AGAIN;

	TCHAR text_again[] = "AGAIN";
	Button btn_over_again(&button, &button_pressed, GAMEX / 2, 10);
	TCHAR text_back[] = "BACK";
	Button btn_over_back(&button, &button_pressed, GAMEX / 2, 13);

	while (true)
	{
		BeginBatchDraw();
		cleardevice();
		//Get Mouse event
		ExMessage msg;
		peekmessage(&msg);
		//Mouse event
		btn_over_again.check(&msg);
		btn_over_back.check(&msg);
		if (btn_over_again.isPressed) { over_state = OverState::AGAIN; }
		if (btn_over_back.isPressed) { over_state = OverState::BACK; }
		//Keyboard event
		if (over_state == OverState::BACK && keyboard.escape()) { btn_over_back.isClicked = true; };
		keyboard.gameover(over_state);
		if (keyboard.enter()) {
			switch (over_state) {
			case(OverState::AGAIN):btn_over_again.isClicked = true; break;
			case(OverState::BACK):btn_over_back.isClicked = true; break;
			}
		}
		//Clicked
		if (btn_over_again.isClicked) { scene_state = SceneState::GAME; return; }
		if (btn_over_back.isClicked) { scene_state = SceneState::MENU; return; }
		switch (over_state) {
		case(OverState::AGAIN):btn_over_again.isPressed = true; btn_over_again.isOn = true; break;
		case(OverState::BACK):btn_over_back.isPressed = true; btn_over_back.isOn = true; break;
		}
		//Image
		putimage(0, 0, &tempImg);		//temp background
		//button
		btn_over_again.display(text_again);	
		btn_over_back.display(text_back);
		EndBatchDraw();
		flushmessage();
		Sleep(TICK_NORM);
	}
}