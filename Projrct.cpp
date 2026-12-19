#include<iostream>
#include<fstream>
#include<cstdlib>
#include<ctime>
#include<string>
#include<iomanip>
using namespace std;
int main()
{
	srand(time(0));
	int cascade[8][8], row, col, moves, score, tmoves, tscores, hints, ptile = 0, stage = 1, points = 0;
	int open[12][4] = { { 0,0,0,0 },{ 1,1,0,0 },{ 0,1,1,0 },{ 0,0,1,1 },{ 1,0,0,1 },{ 1,1,1,0 },{ 0,1,1,1 },{ 1,0,1,1 },{ 1,1,0,1 },{ 1,0,1,0 },{ 0,1,0,1 },{ 1,1,1,1 } };
	int r_dir[4] = { -1,0,1,0 }, c_dir[4] = { 0,1,0,-1 };
	int s_row, s_col, qrow[64], qcol[64], brow[3], bcol[3], no_b, pbat = 0, len;
	string show[24][8], levelnm, name, namet;
	string command, op, neigh, choice, level;
	bool circuit = false, ok;
	for (int i = 0; i < 60; i++)
		cout << "=";
	cout << endl;
	cout << "\033[1;93m" << "   c i r c u i t   c a s c a d e " << "\033[0m" << endl;
	cout << "   connect the source to the batteries. trigger cascades." << endl;
	for (int i = 0; i < 60; i++)
		cout << "=";
	cout << endl;
	do
	{
		ok = true;
		int chars = 0;
		cout << "enter your name: ";
		getline(cin, name);
		for (len = 0; name[len] != '\0'; len++)
			continue;
		if (len <1)
		{
			cout << "  invalid name. use 1 to 20 letters, digits or spaces, with at least one letter." << endl;
			ok = false;
		}
		if (ok)
		{
			for (int j = 0; j<len; j++)
				if ((name[j] >= 65 && name[j] <= 90) || (name[j] >= 97 && name[j] <= 122))
					chars++;
			for (int i = 0; i<len; i++)
			{
				if (name[i] != ' ' && !(name[i] >= 48 && name[i] <= 57) && !(name[i] >= 65 && name[i] <= 90) && !(name[i] >= 97 && name[i] <= 122) || chars == 0)
				{
					ok = false;
					cout << "  invalid name. use 1 to 20 letters, digits or spaces, with at least one letter." << endl;
					break;
				}
			}
		}
		if (ok)
		{
			while (name[len - 1] == ' ')
				name[len - 1] = '\0', len--;
			for (int i = 0, j = 0; name[i] != '\0'; i++)
			{
				if (name[i] == ' '&&j == 0)
					len--;
				else
					namet += name[i], j = 1;
			}
			if (len >= 20)
			{
				cout << "  invalid name. use 1 to 20 letters, digits or spaces, with at least one letter." << endl;
				ok = false;
			}
		}
	} while (!ok);
	cout << "welcome, " << namet << "!\n" << endl;
	string yorn;
	int iter = 1, sum;
	do
	{
		cout << "main menu" << endl;
		cout << "  1  play a level" << endl;
		cout << "  2  how to play" << endl;
		cout << "  3  high scores" << endl;
		cout << "  0  exit" << endl;
		cout << "choice: ";
		do
		{
			sum = 0;
			getline(cin, choice);
			for (int i = 0; choice[i] != '\0'; i++)
				sum++;
			choice[0] -= 48;
			if (sum>1 || (choice[0] > 3 || choice[0] < 0))
			{
				cin.clear();
				cout << " please type a number between 1 and 3" << endl;
				cout << "choice: ";
			}
		} while (sum>1 || (choice[0] > 3 || choice[0] < 0));
		switch (choice[0])
		{
		case 1:
			for (int i = 0; i < 8; i++)
			{
				for (int j = 0; j < 8; j++)
				{
					int rnum = (rand() % 100) + 1;
					if (rnum < 30)
						cascade[i][j] = 9 + rand() % 2;
					else if (rnum < 65)
						cascade[i][j] = 1 + rand() % 4;
					else if (rnum < 90)
						cascade[i][j] = 5 + rand() % 4;
					else
						cascade[i][j] = 11;
				}
			}
			cout << "\nchoose a level" << endl;
			cout << "  1  first spark   moves 25   target  400   hints 3" << endl;
			cout << "  2  twin cells    moves 22   target 1000   hints 3" << endl;
			cout << "  3  power grid    moves 20   target 1800   hints 2" << endl;
			cout << "  0  back" << endl;
			cout << "choice: ";
			do
			{
				sum = 0;
				getline(cin, level);
				for (int i = 0; level[i] != '\0'; i++)
					sum++;
				level[0] -= 48;
				if (sum > 1 || (level[0] > 3 || level[0] < 0))
				{
					cin.clear();
					cout << " please type a number between 1 and 3" << endl;
					cout << "choice: ";
				}
			} while (sum>1 || (level[0] > 3 || level[0] < 0));
			switch (level[0])
			{
			case 1:
				moves = 25, score = 0, hints = 10, tscores = 400, tmoves = 25;
				levelnm = "first spark";
				s_row = 3, s_col = 0, no_b = 1, brow[0] = 3, bcol[0] = 7;
				break;
			case 2:
				moves = 22, score = 0, hints = 3, tscores = 1000, tmoves = 22;
				levelnm = "twin cells";
				s_row = 4, s_col = 0, no_b = 2, brow[0] = 0, bcol[0] = 7, brow[1] = 7, bcol[1] = 7;
				break;
			case 3:
				moves = 20, score = 0, hints = 2, tscores = 1800, tmoves = 20;
				levelnm = "power grid";
				s_row = 3, s_col = 3, no_b = 3, brow[0] = 0, bcol[0] = 7, brow[1] = 0, bcol[1] = 0, brow[2] = 7, bcol[2] = 3;
				break;
			case 0:
				break;
			}
			if (level[0] == 1 || level[0] == 2 || level[0] == 3)
			{
				{
					show[s_row * 3][s_col] = "  |  ";
					show[s_row * 3 + 1][s_col] = "\033[90m--\033[0m", show[s_row * 3 + 1][s_col] += "\033[97;45ms\033[0m", show[s_row * 3 + 1][s_col] += "--";
					show[s_row * 3 + 2][s_col] = "  |  ";
				}
				bool fixed[8][8] = { 0 };
				fixed[s_row][s_col] = true;
				for (int i = 0; i < no_b; i++)
				{
					fixed[brow[i]][bcol[i]] = true;
					cascade[brow[i]][bcol[i]] = 11;
					show[brow[i] * 3][bcol[i]] = "  |  ";
					show[brow[i] * 3 + 1][bcol[i]] = "\033[90m--\033[0m", show[brow[i] * 3 + 1][bcol[i]] += "\033[90;46mb\033[0m", show[brow[i] * 3 + 1][bcol[i]] += "--";
					show[brow[i] * 3 + 2][bcol[i]] = "  |  ";
				}
				do
				{
					for (int i = 0, k = 0; i < 24; i += 3, k++)
					{
						for (int j = 0; j < 8; j++)
						{
							if (fixed[k][j])
								continue;
							else if (cascade[k][j] == 1)
							{
								show[i][j] = "  |  ";
								show[i + 1][j] = "  +--";
								show[i + 2][j] = "     ";
							}
							else if (cascade[k][j] == 2)
							{
								show[i][j] = "     ";
								show[i + 1][j] = "  +--";
								show[i + 2][j] = "  |  ";
							}
							else if (cascade[k][j] == 3)
							{
								show[i][j] = "     ";
								show[i + 1][j] = "--+  ";
								show[i + 2][j] = "  |  ";
							}
							else if (cascade[k][j] == 4)
							{
								show[i][j] = "  |  ";
								show[i + 1][j] = "--+  ";
								show[i + 2][j] = "     ";
							}
							else if (cascade[k][j] == 5)
							{
								show[i][j] = "  |  ";
								show[i + 1][j] = "  +--";
								show[i + 2][j] = "  |  ";
							}
							else if (cascade[k][j] == 6)
							{
								show[i][j] = "     ";
								show[i + 1][j] = "--+--";
								show[i + 2][j] = "  |  ";
							}
							else if (cascade[k][j] == 7)
							{
								show[i][j] = "  |  ";
								show[i + 1][j] = "--+  ";
								show[i + 2][j] = "  |  ";
							}
							else if (cascade[k][j] == 8)
							{
								show[i][j] = "  |  ";
								show[i + 1][j] = "--+--";
								show[i + 2][j] = "     ";
							}
							else if (cascade[k][j] == 9)
							{
								show[i][j] = "  |  ";
								show[i + 1][j] = "  |  ";
								show[i + 2][j] = "  |  ";
							}
							else if (cascade[k][j] == 10)
							{
								show[i][j] = "     ";
								show[i + 1][j] = "-----";
								show[i + 2][j] = "     ";
							}
							else if (cascade[k][j] == 11)
							{
								show[i][j] = "  |  ";
								show[i + 1][j] = "--+--";
								show[i + 2][j] = "  |  ";
							}
						}
					}
					int ntile = 0, ctile = 0;
					cascade[s_row][s_col] = 11;
					qrow[0] = s_row, qcol[0] = s_col, ntile++;
					bool powered[8][8] = { 0 };
					powered[s_row][s_col] = 1;
					while (ctile < ntile)
					{
						int row = qrow[ctile], col = qcol[ctile];
						ctile++;
						for (int i = 0; i < 4; i++)
						{
							int nextr = row + r_dir[i], nextc = col + c_dir[i];
							if (nextr < 0 || nextr>7 || nextc < 0 || nextc>7)
								continue;
							if (powered[nextr][nextc])
								continue;
							else if (open[cascade[row][col]][i] && open[cascade[nextr][nextc]][(i + 2) % 4])
							{
								powered[nextr][nextc] = 1;
								qrow[ntile] = nextr, qcol[ntile] = nextc, ntile++;
							}
						}
					}
					for (int i = 0; i < no_b; i++)
					{
						if (powered[brow[i]][bcol[i]] == 1)
							circuit = 1, pbat++;
					}
					if (!circuit)
					{
						for (int i = 0; i < 60; i++)
							cout << "=";
						cout << endl;
						cout << " level " << level[0] << " : " << levelnm << "        player: " << namet << endl;
						cout << " moves left: " << moves << "/" << tmoves << "    " << "score: " << "\033[1;93m" << score << " / " << tscores << "\033[0m    hints: " << hints << endl;
						for (int i = 0; i < 60; i++)
							cout << "=";
						cout << endl;
						for (int i = 0, l = 1; i < 24; i++)
						{
							if (i == 0)
								cout << "\n\033[1;96m       1    2    3    4    5    6    7    8\033[0m" << endl;
							for (int j = 0; j < 8; j++)
							{
								if (j == 0 && i % 3 == 1)
									cout << "   " << "\033[1;96m" << l << "\033[0m" << " ";
								else if (j == 0)
									cout << "     ";
								string center = show[i][j];
								if (powered[i / 3][j] && !(fixed[i / 3][j]))
								{
									bool red[5] = { false, false, false, false, false };
									for (int d = 0; d < 4; d++)
									{
										int nr = (i / 3) + r_dir[d], nc = j + c_dir[d];
										if (nr < 0 || nr > 7 || nc < 0 || nc > 7)
										{
											if (i == 0 && d == 0)
												red[2] = 1;
											else if (d == 2 && i == 23)
												red[2] = 1;
											else if (j == 0 && d == 3)
												red[0] = 1, red[1] = 1;
											else if (j == 7 && d == 1)
												red[3] = 1, red[4] = 1;
										}
										else if (open[cascade[i / 3][j]][d] && !open[cascade[nr][nc]][(d + 2) % 4])
										{
											if (d == 1 && i % 3 == 1)
												red[3] = 1, red[4] = 1;
											else if (d == 3 && i % 3 == 1)
												red[0] = 1, red[1] = 1;
											else if (d == 0 && i % 3 == 0)
												red[2] = true;
											else if (d == 2 && i % 3 == 2)
												red[2] = true;
										}
									}
									for (int x = 0; x < 5; x++)
									{
										if (i % 3 == 1 && x == 2)
											cout << "\033[1;93m*\033[0m";
										else if (red[x])
											cout << "\033[31m" << center[x] << "\033[0m";
										else
											cout << "\033[1;93m" << center[x] << "\033[0m";
									}
								}
								else
									cout << center;
								if (j == 7 && i % 3 == 1)
									cout << " " << "\033[1;96m" << l++ << "\033[0m";
							}
							cout << endl;
							if (i == 23)
								cout << "\033[1;96m       1    2    3    4    5    6    7    8\033[0m\n" << endl;
						}
						cout << "commands: r row col | s row col u/d/l/r | h = hint | help | q = quit" << endl << ">";
						int count = 0;
						command = "", op = "", neigh = "", row = 0, col = 0;
						getline(cin, command);
						for (int i = 0; command[i] != '\0';)
						{
							while (command[i] != ' '&&command[i] != '\0')
							{
								if (count == 0)
								{
									command[i] = toupper(command[i]);
									op += command[i];
								}
								else if (count == 1)
									row = row * 10 + (command[i] - 48);
								else if (count == 2)
									col = col * 10 + (command[i] - 48);
								else if (count == 3)
								{
									command[i] = toupper(command[i]);
									neigh += command[i];
								}
								i++;
							}
							if (i > 0 && command[i] == ' '&&command[i - 1] != ' ')
								i++, count++;
							else if (command[i] == ' ')
								i++;
						}
						if (op == "r" || op == "rotate")
						{
							if (row > 8 || row < 1 || col>8 || col < 1)
								cout << " \033[31mrow and column must be 1 to 8\033[0m" << endl;
							else if (fixed[row - 1][col - 1])
								cout << "\033[31m that tile is fixed and cannot be rotated.\n \033[0m" << endl;
							else if (cascade[row - 1][col - 1] >= 1 && cascade[row - 1][col - 1] <= 4)
							{
								cascade[row - 1][col - 1] = (cascade[row - 1][col - 1] % 4) + 1;
								moves--;
							}
							else if (cascade[row - 1][col - 1] >= 5 && cascade[row - 1][col - 1] <= 8)
							{
								cascade[row - 1][col - 1] = (cascade[row - 1][col - 1] % 4) + 5;
								moves--;
							}
							else if (cascade[row - 1][col - 1] == 9 || cascade[row - 1][col - 1] == 10)
							{
								cascade[row - 1][col - 1] = (cascade[row - 1][col - 1] % 2) + 9;
								moves--;
							}
							else if (cascade[row - 1][col - 1] == 11)
								cout << "\033[31m" << "a cross looks the same in every direction. rotating it changes nothing" << "\033[0m" << endl;
							else
								cout << "\033[31m type a command. help shows the list.\033[0m" << endl;
						}
						else if (op == "s" || op == "swap")
						{
							int temp;
							if (row > 8 || row < 1 || col>8 || col < 1)
								cout << "\033[31mboth tiles must be on the board.\033[0m" << endl;
							else if (fixed[row - 1][col - 1])
								cout << "\033[31mfixed tiles (s and b) cannot be swapped.\033[0m" << endl;
							else if (neigh == "u" || neigh == "up")
							{
								if (row == 1)
									cout << "\033[31mboth tiles must be on the board.\033[0m" << endl;
								else if (fixed[row - 2][col - 1])
									cout << "\033[31mfixed tiles (s and b) cannot be swapped.\033[0m" << endl;
								else if (cascade[row - 1][col - 1] == cascade[row - 2][col - 1])
									cout << "\033[31mthe two tiles are identical. swapping changes nothing..\033[0m" << endl;
								else
								{
									temp = cascade[row - 1][col - 1];
									cascade[row - 1][col - 1] = cascade[row - 2][col - 1];
									cascade[row - 2][col - 1] = temp;
									moves--;
								}
							}
							else if (neigh == "d" || neigh == "down")
							{
								if (row == 8)
									cout << "\033[31mboth tiles must be on the board.\033[0m" << endl;
								else if (fixed[row][col - 1])
									cout << "\033[31mfixed tiles (s and b) cannot be swapped.\033[0m" << endl;
								else if (cascade[row - 1][col - 1] == cascade[row][col - 1])
									cout << "\033[31mthe two tiles are identical. swapping changes nothing..\033[0m" << endl;
								else
								{
									temp = cascade[row - 1][col - 1];
									cascade[row - 1][col - 1] = cascade[row][col - 1];
									cascade[row][col - 1] = temp;
									moves--;
								}
							}
							else if (neigh == "left" || neigh == "l")
							{
								if (col == 1)
									cout << "\033[31mboth tiles must be on the board.\033[0m" << endl;
								else if (fixed[row - 1][col - 2])
									cout << "\033[31mfixed tiles (s and b) cannot be swapped.\033[0m" << endl;
								else if (cascade[row - 1][col - 1] == cascade[row - 1][col - 2])
									cout << "\033[31mthe two tiles are identical. swapping changes nothing..\033[0m" << endl;
								else
								{
									temp = cascade[row - 1][col - 1];
									cascade[row - 1][col - 1] = cascade[row - 1][col - 2];
									cascade[row - 1][col - 2] = temp;
									moves--;
								}
							}
							else if (neigh == "right" || neigh == "r")
							{
								if (col == 8)
									cout << "\033[31mboth tiles must be on the board.\033[0m" << endl;
								else if (fixed[row - 1][col])
									cout << "\033[31mfixed tiles (s and b) cannot be swapped.\033[0m" << endl;
								else if (cascade[row - 1][col - 1] == cascade[row - 1][col])
									cout << "\033[31mthe two tiles are identical. swapping changes nothing..\033[0m" << endl;
								else
								{
									temp = cascade[row - 1][col - 1];
									cascade[row - 1][col - 1] = cascade[row - 1][col];
									cascade[row - 1][col] = temp;
									moves--;
								}
							}
							else
								cout << "\033[31musage: s row col u/d/l/r   (example: s 4 2 r)\033[0m" << endl;
						}
						else if (op == "h" || op == "hint")
						{
							if (hints == 0)
								cout << "no hints left!" << endl;
							else
							{
								int currenttiles = 0;
								for (int i = 0; i < 8; i++)
								{
									for (int j = 0; j < 8; j++)
									{
										if (powered[i][j] && !fixed[i][j])
											currenttiles++;
									}
								}
								int besttype = -1, bestrow = -1, bestcol = -1, besttiles = currenttiles;
								bool foundcircuit = false;
								for (int i = 0; i < 8 && !foundcircuit; i++)
								{
									for (int j = 0; j < 8 && !foundcircuit; j++)
									{
										for (int action = 0; action < 3 && !foundcircuit; action++)
										{
											if (fixed[i][j])
												continue;
											int testboard[8][8];
											for (int r = 0; r < 8; r++)
											{
												for (int c = 0; c < 8; c++)
													testboard[r][c] = cascade[r][c];
											}
											bool legal = true;
											if (action == 0)
											{
												if (testboard[i][j] >= 1 && testboard[i][j] <= 4)
													testboard[i][j] = (testboard[i][j] % 4) + 1;
												else if (testboard[i][j] >= 5 && testboard[i][j] <= 8)
													testboard[i][j] = (testboard[i][j] % 4) + 5;
												else if (testboard[i][j] == 9 || testboard[i][j] == 10)
													testboard[i][j] = (testboard[i][j] % 2) + 9;
												else
													legal = false;
											}
											else if (action == 1)
											{
												if (j == 7 || fixed[i][j + 1] || testboard[i][j] == testboard[i][j + 1])
													legal = false;
												else
												{
													int temp = testboard[i][j];
													testboard[i][j] = testboard[i][j + 1];
													testboard[i][j + 1] = temp;
												}
											}
											else if (action == 2)
											{
												if (i == 7 || fixed[i + 1][j] || testboard[i][j] == testboard[i + 1][j])
													legal = false;
												else
												{
													int temp = testboard[i][j];
													testboard[i][j] = testboard[i + 1][j];
													testboard[i + 1][j] = temp;
												}
											}
											if (!legal)
												continue;
											int ntile = 0, ctile = 0, temptile = 0;
											qrow[0] = s_row, qcol[0] = s_col, ntile++;
											bool tpowered[8][8] = { 0 };
											tpowered[s_row][s_col] = 1;
											while (ctile < ntile)
											{
												int row = qrow[ctile], col = qcol[ctile];
												ctile++;
												for (int i = 0; i < 4; i++)
												{
													int nextr = row + r_dir[i], nextc = col + c_dir[i];
													if (nextr < 0 || nextr>7 || nextc < 0 || nextc>7)
														continue;
													if (tpowered[nextr][nextc])
														continue;
													else if (open[testboard[row][col]][i] && open[testboard[nextr][nextc]][(i + 2) % 4])
													{
														tpowered[nextr][nextc] = 1;
														qrow[ntile] = nextr, qcol[ntile] = nextc, ntile++;
													}
												}
											}
											for (int r = 0; r < 8; r++)
											{
												for (int c = 0; c < 8; c++)
												{
													if (tpowered[r][c] && !fixed[r][c])
														temptile++;
												}
											}
											for (int b = 0; b < no_b; b++)
											{
												if (tpowered[brow[b]][bcol[b]])
													foundcircuit = true;
											}
											if (foundcircuit || temptile>besttiles)
											{
												besttype = action;
												bestrow = i;
												bestcol = j;
												besttiles = temptile;
											}
										}
									}
								}
								hints--;
								if (foundcircuit || besttype != -1)
								{
									if (foundcircuit)
										cout << "hint: this move completes a circuit: ";
									else
										cout << "powered tiles can increase from " << currenttiles << " to " << besttiles << "." << endl << "hint: try ";
									if (besttype == 0)
										cout << "r " << bestrow + 1 << " " << bestcol + 1 << endl;
									else if (besttype == 1)
										cout << "s " << bestrow + 1 << " " << bestcol + 1 << " r" << endl;
									else
										cout << "s " << bestrow + 1 << " " << bestcol + 1 << " d" << endl;
								}
								else
								{
									cout << "no single move helps." << endl;
								}
							}
						}
						else if (op == "q" || op == "quit")
						{
							cout << "quit this level ? your score will not be saved. (y / n) :";
							cin >> yorn;
							for (int i = 0; yorn[i] != '\0'; i++)
								yorn[i] = toupper(yorn[i]);
							if ((iter >= 1 || moves == 0) && op != "q" || op != "quit")
								cin.ignore();
						}
						else if (op == "help")
						{
							cout << endl << "commands (capital or small letters both work)" << endl;
							cout << "   r row col          rotate a tile a quarter turn clockwise.example: r 4 2" << endl;
							cout << "	s row col dir      swap a tile with its neighbour u, d, l or r.example : s 4 2 r" << endl;
							cout << "	h                  hint : suggests a good move(limited, does not use a move)" << endl;
							cout << "	help               show this list" << endl;
							cout << "	q                  quit the level(asks to confirm)" << endl << endl;
							cout << "	symbols" << endl;
							cout << "	s = source(energy starts here)     b = battery(connect it to score)" << endl;
							cout << "	| and -= straight wire + = corner, t - junction or cross   * = powered wire" << endl;
							cout << "	yellow = powered.white = connected, no power.red arm = powered but leads nowhere." << endl;
							cout << "	two tiles connect only when both have an arm on the side they share." << endl << endl;
						}
						else
							cout << "\033[31m type a command. help shows the list.\033[0m" << endl;
						if (moves == 0)
						{
							int ntile = 0, ctile = 0;
							cascade[s_row][s_col] = 11;
							qrow[0] = s_row, qcol[0] = s_col, ntile++;
							bool powered[8][8] = { 0 };
							powered[s_row][s_col] = 1;
							while (ctile < ntile)
							{
								int row = qrow[ctile], col = qcol[ctile];
								ctile++;
								for (int i = 0; i < 4; i++)
								{
									int nextr = row + r_dir[i], nextc = col + c_dir[i];
									if (nextr < 0 || nextr>7 || nextc < 0 || nextc>7)
										continue;
									if (powered[nextr][nextc])
										continue;
									else if (open[cascade[row][col]][i] && open[cascade[nextr][nextc]][(i + 2) % 4])
									{
										powered[nextr][nextc] = 1;
										qrow[ntile] = nextr, qcol[ntile] = nextc, ntile++;
									}
								}
							}
							for (int i = 0; i < no_b; i++)
							{
								if (powered[brow[i]][bcol[i]] == 1)
									circuit = 1, pbat++;
							}
						}
					}
					if (circuit || (moves == tmoves&&circuit))
					{
						for (int i = 0; i < 8; i++)
						{
							for (int j = 0; j < 8; j++)
							{
								if (powered[i][j] == 1 && !fixed[i][j])
								{
									int rnum = (rand() % 100) + 1;
									if (rnum < 30)
										cascade[i][j] = 9 + rand() % 2;
									else if (rnum < 65)
										cascade[i][j] = 1 + rand() % 4;
									else if (rnum < 90)
										cascade[i][j] = 5 + rand() % 4;
									else
										cascade[i][j] = 11;
									ptile++;
								}
							}
						}
						if (moves != tmoves)
						{
							score += ptile * 10 * stage + pbat * 100;
							cout << "\033[92mcircuit! stage" << stage << ": " << ptile << " tiles x 10 x" << stage << " + " << pbat << " battery x 100 = " << ptile * 10 * stage + pbat * 100 << "points\033[0m" << endl << endl;
							if ((ptile * 10 * stage + pbat * 100) > points)
								points = ptile * 10 * stage + pbat * 100;
							if (score >= tscores)
							{
								cout << "\033[92m *** level complete! ***\033[0m" << endl;
								cout << "score " << score << " + bonus " << moves * 10 << " (" << moves << "moves left x 10) = " << score + (moves * 10) << endl;
								cout << " moves used : " << tmoves - moves << "   best stage : " << points << " points   cascades : 0" << endl << endl;
								points = 0;
								{
									int totalscores = 0, scoreread[100], levelread[100];
									string nameread[100];
									ifstream read;
									ofstream file, fscores;
									read.open("highscores.txt");
									read >> totalscores;
									read.seekg(3, ios::beg);
									for (int j = 0; j<totalscores; j++)
										(getline(read, nameread[j]), read >> scoreread[j] >> levelread[j]), read.ignore();
									file.open("highscores.txt", ios::out);
									file << totalscores + 1 << endl;
									for (int k = 0; k < totalscores; k++)
										file << nameread[k] << endl << scoreread[k] << " " << levelread[k] << endl;
									file << namet << endl << score + (moves * 10) << " " << static_cast<int>(level[0]) << endl;
									file.close();
								}
								moves = 0;
							}
						}
						ptile = 0, pbat = 0;
					}
					if (moves == 0 && !circuit)
					{
						cout << "\033[31m*** out of moves ***\033[0m" << endl;
						cout << "final score : " << score << " (target was " << tscores << ")" << endl;
						cout << "best stage : " << points << " points   cascades : 0" << endl;
					}
					circuit = false;
				} while (((op != "q" && op != "quit") || (yorn != "y" && yorn != "yes")) && moves > 0 && score < tscores);
			}
			break;
		case 2:
			cout << "\nhow to play" << endl;
			cout << "  the board is an 8 x 8 grid of wire tiles. energy leaves the source s and" << endl;
			cout << "  flows along wires. two tiles connect only when both have an arm on the shared side." << endl;
			cout << "  rotate or swap tiles to build a path from s to a battery b." << endl << endl;
			cout << "  when a battery is powered you complete a circuit:" << endl;
			cout << "    - every powered wire tile is removed and replaced by a new random tile;" << endl;
			cout << "    - points = tiles x 10 x stage multiplier + 100 for each powered battery;" << endl;
			cout << "    - if the new tiles form another circuit, it is a cascade: the next stage" << endl;
			cout << "      scores again with a bigger multiplier (x2, then x3 at most), up to 10 stages." << endl << endl;
			cout << "  each rotate or swap uses one move. hints and help are free." << endl;
			cout << "  reach the target score before your moves run out to win the level." << endl;
			cout << "  moves you have left give a bonus of 10 points each." << endl << endl;
			cout << "commands (capital or small letters both work)" << endl;
			cout << "  r row col          rotate a tile a quarter turn clockwise.   example: r 4 2" << endl;
			cout << "  s row col dir      swap a tile with its neighbour u, d, l or r. example: s 4 2 r" << endl;
			cout << "  h                  hint: suggests a good move (limited, does not use a move)" << endl;
			cout << "  help               show this list" << endl;
			cout << "  q                  quit the level (asks to confirm)" << endl << endl;
			cout << "symbols" << endl;
			cout << "  s = source (energy starts here)     b = battery (connect it to score)" << endl;
			cout << "  | and - = straight wire   + = corner, t-junction or cross   * = powered wire" << endl;
			cout << "  yellow = powered.  white = connected, no power.  red arm = powered but leads nowhere." << endl;
			cout << "  two tiles connect only when both have an arm on the side they share." << endl;
			break;
		case 3:
		{
			int score[100], level[100];
			string name[100], tname;
			ifstream read;
			read.open("highscores.txt");
			if (!read)
				cout << "no highscores" << endl;

			else
			{
				cout << "  highscores" << endl;
				int i = 0, temps, templ;
				read >> i;
				read.seekg(3, ios::beg);
				for (int j = 0; j<i; j++)
					(getline(read, name[j]), read >> score[j] >> level[j]), read.ignore();
				read.close();
				if (i == 0)
					cout << "no highscores yet" << endl;
				for (int j = 0; j <i - 1; j++)
				{
					for (int k = j; k < i; k++)
					{
						if (score[j] < score[k])
						{
							temps = score[j], templ = level[j], tname = name[j];
							score[j] = score[k], level[j] = level[k], name[j] = name[k];
							score[k] = temps, level[k] = templ, name[k] = tname;
						}
					}
				}
				for (int l = 0; l <i&&l<5 && name[l] != "\0"; l++)
				{
					if (l == 0)
						cout << "rank  name\t\t score  level" << endl;
					cout << setw(4) << l + 1 << "  " << left << setw(18) << name[l] << right << setw(5) << score[l] << setw(5) << level[l] << endl;
				}
			}
		}
		break;
		case 0:
			break;
		}
	} while (choice[0] != 0 && iter++ <= 500);
//}
//#include<iostream>
//#include<fstream>
//#include<cstdlib>
//#include<ctime>
//#include<string>
//#include<iomanip>
//using namespace std;
//int main()
//{
	srand(time(0));
	int cascade[8][8], row, col, moves, score, tmoves, tscores, hints, ptile = 0, stage = 1, points = 0;
	int open[12][4] = { { 0,0,0,0 },{ 1,1,0,0 },{ 0,1,1,0 },{ 0,0,1,1 },{ 1,0,0,1 },{ 1,1,1,0 },{ 0,1,1,1 },{ 1,0,1,1 },{ 1,1,0,1 },{ 1,0,1,0 },{ 0,1,0,1 },{ 1,1,1,1 } };
	int r_dir[4] = { -1,0,1,0 }, c_dir[4] = { 0,1,0,-1 };
	int s_row, s_col, qrow[64], qcol[64], brow[3], bcol[3], no_b, pbat = 0, len;
	string show[24][8], levelnm, name, namet;
	string command, op, neigh, choice, level;
	bool circuit = false, ok;
	for (int i = 0; i < 60; i++)
		cout << "=";
	cout << endl;
	cout << "\033[1;93m" << "   c i r c u i t   c a s c a d e " << "\033[0m" << endl;
	cout << "   connect the source to the batteries. trigger cascades." << endl;
	for (int i = 0; i < 60; i++)
		cout << "=";
	cout << endl;
	do
	{
		ok = true;
		int chars = 0;
		cout << "enter your name: ";
		getline(cin, name);
		for (len = 0; name[len] != '\0'; len++)
			continue;
		if (len <1)
		{
			cout << "  invalid name. use 1 to 20 letters, digits or spaces, with at least one letter." << endl;
			ok = false;
		}
		if (ok)
		{
			for (int j = 0; j<len; j++)
				if ((name[j] >= 65 && name[j] <= 90) || (name[j] >= 97 && name[j] <= 122))
					chars++;
			for (int i = 0; i<len; i++)
			{
				if (name[i] != ' ' && !(name[i] >= 48 && name[i] <= 57) && !(name[i] >= 65 && name[i] <= 90) && !(name[i] >= 97 && name[i] <= 122) || chars == 0)
				{
					ok = false;
					cout << "  invalid name. use 1 to 20 letters, digits or spaces, with at least one letter." << endl;
					break;
				}
			}
		}
		if (ok)
		{
			while (name[len - 1] == ' ')
				name[len - 1] = '\0', len--;
			for (int i = 0, j = 0; name[i] != '\0'; i++)
			{
				if (name[i] == ' '&&j == 0)
					len--;
				else
					namet += name[i], j = 1;
			}
			if (len >= 20)
			{
				cout << "  invalid name. use 1 to 20 letters, digits or spaces, with at least one letter." << endl;
				ok = false;
			}
		}
	} while (!ok);
	cout << "welcome, " << namet << "!\n" << endl;
	string yorn;
	int iter = 1, sum;
	do
	{
		cout << "main menu" << endl;
		cout << "  1  play a level" << endl;
		cout << "  2  how to play" << endl;
		cout << "  3  high scores" << endl;
		cout << "  0  exit" << endl;
		cout << "choice: ";
		do
		{
			sum = 0;
			getline(cin, choice);
			for (int i = 0; choice[i] != '\0'; i++)
				sum++;
			choice[0] -= 48;
			if (sum>1 || (choice[0] > 3 || choice[0] < 0))
			{
				cin.clear();
				cout << " please type a number between 1 and 3" << endl;
				cout << "choice: ";
			}
		} while (sum>1 || (choice[0] > 3 || choice[0] < 0));
		switch (choice[0])
		{
		case 1:
			for (int i = 0; i < 8; i++)
			{
				for (int j = 0; j < 8; j++)
				{
					int rnum = (rand() % 100) + 1;
					if (rnum < 30)
						cascade[i][j] = 9 + rand() % 2;
					else if (rnum < 65)
						cascade[i][j] = 1 + rand() % 4;
					else if (rnum < 90)
						cascade[i][j] = 5 + rand() % 4;
					else
						cascade[i][j] = 11;
				}
			}
			cout << "\nchoose a level" << endl;
			cout << "  1  first spark   moves 25   target  400   hints 3" << endl;
			cout << "  2  twin cells    moves 22   target 1000   hints 3" << endl;
			cout << "  3  power grid    moves 20   target 1800   hints 2" << endl;
			cout << "  0  back" << endl;
			cout << "choice: ";
			do
			{
				sum = 0;
				getline(cin, level);
				for (int i = 0; level[i] != '\0'; i++)
					sum++;
				level[0] -= 48;
				if (sum > 1 || (level[0] > 3 || level[0] < 0))
				{
					cin.clear();
					cout << " please type a number between 1 and 3" << endl;
					cout << "choice: ";
				}
			} while (sum>1 || (level[0] > 3 || level[0] < 0));
			switch (level[0])
			{
			case 1:
				moves = 25, score = 0, hints = 10, tscores = 400, tmoves = 25;
				levelnm = "first spark";
				s_row = 3, s_col = 0, no_b = 1, brow[0] = 3, bcol[0] = 7;
				break;
			case 2:
				moves = 22, score = 0, hints = 3, tscores = 1000, tmoves = 22;
				levelnm = "twin cells";
				s_row = 4, s_col = 0, no_b = 2, brow[0] = 0, bcol[0] = 7, brow[1] = 7, bcol[1] = 7;
				break;
			case 3:
				moves = 20, score = 0, hints = 2, tscores = 1800, tmoves = 20;
				levelnm = "power grid";
				s_row = 3, s_col = 3, no_b = 3, brow[0] = 0, bcol[0] = 7, brow[1] = 0, bcol[1] = 0, brow[2] = 7, bcol[2] = 3;
				break;
			case 0:
				break;
			}
			if (level[0] == 1 || level[0] == 2 || level[0] == 3)
			{
				{
					show[s_row * 3][s_col] = "  |  ";
					show[s_row * 3 + 1][s_col] = "\033[90m--\033[0m", show[s_row * 3 + 1][s_col] += "\033[97;45ms\033[0m", show[s_row * 3 + 1][s_col] += "--";
					show[s_row * 3 + 2][s_col] = "  |  ";
				}
				bool fixed[8][8] = { 0 };
				fixed[s_row][s_col] = true;
				for (int i = 0; i < no_b; i++)
				{
					fixed[brow[i]][bcol[i]] = true;
					cascade[brow[i]][bcol[i]] = 11;
					show[brow[i] * 3][bcol[i]] = "  |  ";
					show[brow[i] * 3 + 1][bcol[i]] = "\033[90m--\033[0m", show[brow[i] * 3 + 1][bcol[i]] += "\033[90;46mb\033[0m", show[brow[i] * 3 + 1][bcol[i]] += "--";
					show[brow[i] * 3 + 2][bcol[i]] = "  |  ";
				}
				do
				{
					for (int i = 0, k = 0; i < 24; i += 3, k++)
					{
						for (int j = 0; j < 8; j++)
						{
							if (fixed[k][j])
								continue;
							else if (cascade[k][j] == 1)
							{
								show[i][j] = "  |  ";
								show[i + 1][j] = "  +--";
								show[i + 2][j] = "     ";
							}
							else if (cascade[k][j] == 2)
							{
								show[i][j] = "     ";
								show[i + 1][j] = "  +--";
								show[i + 2][j] = "  |  ";
							}
							else if (cascade[k][j] == 3)
							{
								show[i][j] = "     ";
								show[i + 1][j] = "--+  ";
								show[i + 2][j] = "  |  ";
							}
							else if (cascade[k][j] == 4)
							{
								show[i][j] = "  |  ";
								show[i + 1][j] = "--+  ";
								show[i + 2][j] = "     ";
							}
							else if (cascade[k][j] == 5)
							{
								show[i][j] = "  |  ";
								show[i + 1][j] = "  +--";
								show[i + 2][j] = "  |  ";
							}
							else if (cascade[k][j] == 6)
							{
								show[i][j] = "     ";
								show[i + 1][j] = "--+--";
								show[i + 2][j] = "  |  ";
							}
							else if (cascade[k][j] == 7)
							{
								show[i][j] = "  |  ";
								show[i + 1][j] = "--+  ";
								show[i + 2][j] = "  |  ";
							}
							else if (cascade[k][j] == 8)
							{
								show[i][j] = "  |  ";
								show[i + 1][j] = "--+--";
								show[i + 2][j] = "     ";
							}
							else if (cascade[k][j] == 9)
							{
								show[i][j] = "  |  ";
								show[i + 1][j] = "  |  ";
								show[i + 2][j] = "  |  ";
							}
							else if (cascade[k][j] == 10)
							{
								show[i][j] = "     ";
								show[i + 1][j] = "-----";
								show[i + 2][j] = "     ";
							}
							else if (cascade[k][j] == 11)
							{
								show[i][j] = "  |  ";
								show[i + 1][j] = "--+--";
								show[i + 2][j] = "  |  ";
							}
						}
					}
					int ntile = 0, ctile = 0;
					cascade[s_row][s_col] = 11;
					qrow[0] = s_row, qcol[0] = s_col, ntile++;
					bool powered[8][8] = { 0 };
					powered[s_row][s_col] = 1;
					while (ctile < ntile)
					{
						int row = qrow[ctile], col = qcol[ctile];
						ctile++;
						for (int i = 0; i < 4; i++)
						{
							int nextr = row + r_dir[i], nextc = col + c_dir[i];
							if (nextr < 0 || nextr>7 || nextc < 0 || nextc>7)
								continue;
							if (powered[nextr][nextc])
								continue;
							else if (open[cascade[row][col]][i] && open[cascade[nextr][nextc]][(i + 2) % 4])
							{
								powered[nextr][nextc] = 1;
								qrow[ntile] = nextr, qcol[ntile] = nextc, ntile++;
							}
						}
					}
					for (int i = 0; i < no_b; i++)
					{
						if (powered[brow[i]][bcol[i]] == 1)
							circuit = 1, pbat++;
					}
					if (!circuit)
					{
						for (int i = 0; i < 60; i++)
							cout << "=";
						cout << endl;
						cout << " level " << level[0] << " : " << levelnm << "        player: " << namet << endl;
						cout << " moves left: " << moves << "/" << tmoves << "    " << "score: " << "\033[1;93m" << score << " / " << tscores << "\033[0m    hints: " << hints << endl;
						for (int i = 0; i < 60; i++)
							cout << "=";
						cout << endl;
						for (int i = 0, l = 1; i < 24; i++)
						{
							if (i == 0)
								cout << "\n\033[1;96m       1    2    3    4    5    6    7    8\033[0m" << endl;
							for (int j = 0; j < 8; j++)
							{
								if (j == 0 && i % 3 == 1)
									cout << "   " << "\033[1;96m" << l << "\033[0m" << " ";
								else if (j == 0)
									cout << "     ";
								string center = show[i][j];
								if (powered[i / 3][j] && !(fixed[i / 3][j]))
								{
									bool red[5] = { false, false, false, false, false };
									for (int d = 0; d < 4; d++)
									{
										int nr = (i / 3) + r_dir[d], nc = j + c_dir[d];
										if (nr < 0 || nr > 7 || nc < 0 || nc > 7)
										{
											if (i == 0 && d == 0)
												red[2] = 1;
											else if (d == 2 && i == 23)
												red[2] = 1;
											else if (j == 0 && d == 3)
												red[0] = 1, red[1] = 1;
											else if (j == 7 && d == 1)
												red[3] = 1, red[4] = 1;
										}
										else if (open[cascade[i / 3][j]][d] && !open[cascade[nr][nc]][(d + 2) % 4])
										{
											if (d == 1 && i % 3 == 1)
												red[3] = 1, red[4] = 1;
											else if (d == 3 && i % 3 == 1)
												red[0] = 1, red[1] = 1;
											else if (d == 0 && i % 3 == 0)
												red[2] = true;
											else if (d == 2 && i % 3 == 2)
												red[2] = true;
										}
									}
									for (int x = 0; x < 5; x++)
									{
										if (i % 3 == 1 && x == 2)
											cout << "\033[1;93m*\033[0m";
										else if (red[x])
											cout << "\033[31m" << center[x] << "\033[0m";
										else
											cout << "\033[1;93m" << center[x] << "\033[0m";
									}
								}
								else
									cout << center;
								if (j == 7 && i % 3 == 1)
									cout << " " << "\033[1;96m" << l++ << "\033[0m";
							}
							cout << endl;
							if (i == 23)
								cout << "\033[1;96m       1    2    3    4    5    6    7    8\033[0m\n" << endl;
						}
						cout << "commands: r row col | s row col u/d/l/r | h = hint | help | q = quit" << endl << ">";
						int count = 0;
						command = "", op = "", neigh = "", row = 0, col = 0;
						getline(cin, command);
						for (int i = 0; command[i] != '\0';)
						{
							while (command[i] != ' '&&command[i] != '\0')
							{
								if (count == 0)
								{
									command[i] = toupper(command[i]);
									op += command[i];
								}
								else if (count == 1)
									row = row * 10 + (command[i] - 48);
								else if (count == 2)
									col = col * 10 + (command[i] - 48);
								else if (count == 3)
								{
									command[i] = toupper(command[i]);
									neigh += command[i];
								}
								i++;
							}
							if (i > 0 && command[i] == ' '&&command[i - 1] != ' ')
								i++, count++;
							else if (command[i] == ' ')
								i++;
						}
						if (op == "r" || op == "rotate")
						{
							if (row > 8 || row < 1 || col>8 || col < 1)
								cout << " \033[31mrow and column must be 1 to 8\033[0m" << endl;
							else if (fixed[row - 1][col - 1])
								cout << "\033[31m that tile is fixed and cannot be rotated.\n \033[0m" << endl;
							else if (cascade[row - 1][col - 1] >= 1 && cascade[row - 1][col - 1] <= 4)
							{
								cascade[row - 1][col - 1] = (cascade[row - 1][col - 1] % 4) + 1;
								moves--;
							}
							else if (cascade[row - 1][col - 1] >= 5 && cascade[row - 1][col - 1] <= 8)
							{
								cascade[row - 1][col - 1] = (cascade[row - 1][col - 1] % 4) + 5;
								moves--;
							}
							else if (cascade[row - 1][col - 1] == 9 || cascade[row - 1][col - 1] == 10)
							{
								cascade[row - 1][col - 1] = (cascade[row - 1][col - 1] % 2) + 9;
								moves--;
							}
							else if (cascade[row - 1][col - 1] == 11)
								cout << "\033[31m" << "a cross looks the same in every direction. rotating it changes nothing" << "\033[0m" << endl;
							else
								cout << "\033[31m type a command. help shows the list.\033[0m" << endl;
						}
						else if (op == "s" || op == "swap")
						{
							int temp;
							if (row > 8 || row < 1 || col>8 || col < 1)
								cout << "\033[31mboth tiles must be on the board.\033[0m" << endl;
							else if (fixed[row - 1][col - 1])
								cout << "\033[31mfixed tiles (s and b) cannot be swapped.\033[0m" << endl;
							else if (neigh == "u" || neigh == "up")
							{
								if (row == 1)
									cout << "\033[31mboth tiles must be on the board.\033[0m" << endl;
								else if (fixed[row - 2][col - 1])
									cout << "\033[31mfixed tiles (s and b) cannot be swapped.\033[0m" << endl;
								else if (cascade[row - 1][col - 1] == cascade[row - 2][col - 1])
									cout << "\033[31mthe two tiles are identical. swapping changes nothing..\033[0m" << endl;
								else
								{
									temp = cascade[row - 1][col - 1];
									cascade[row - 1][col - 1] = cascade[row - 2][col - 1];
									cascade[row - 2][col - 1] = temp;
									moves--;
								}
							}
							else if (neigh == "d" || neigh == "down")
							{
								if (row == 8)
									cout << "\033[31mboth tiles must be on the board.\033[0m" << endl;
								else if (fixed[row][col - 1])
									cout << "\033[31mfixed tiles (s and b) cannot be swapped.\033[0m" << endl;
								else if (cascade[row - 1][col - 1] == cascade[row][col - 1])
									cout << "\033[31mthe two tiles are identical. swapping changes nothing..\033[0m" << endl;
								else
								{
									temp = cascade[row - 1][col - 1];
									cascade[row - 1][col - 1] = cascade[row][col - 1];
									cascade[row][col - 1] = temp;
									moves--;
								}
							}
							else if (neigh == "left" || neigh == "l")
							{
								if (col == 1)
									cout << "\033[31mboth tiles must be on the board.\033[0m" << endl;
								else if (fixed[row - 1][col - 2])
									cout << "\033[31mfixed tiles (s and b) cannot be swapped.\033[0m" << endl;
								else if (cascade[row - 1][col - 1] == cascade[row - 1][col - 2])
									cout << "\033[31mthe two tiles are identical. swapping changes nothing..\033[0m" << endl;
								else
								{
									temp = cascade[row - 1][col - 1];
									cascade[row - 1][col - 1] = cascade[row - 1][col - 2];
									cascade[row - 1][col - 2] = temp;
									moves--;
								}
							}
							else if (neigh == "right" || neigh == "r")
							{
								if (col == 8)
									cout << "\033[31mboth tiles must be on the board.\033[0m" << endl;
								else if (fixed[row - 1][col])
									cout << "\033[31mfixed tiles (s and b) cannot be swapped.\033[0m" << endl;
								else if (cascade[row - 1][col - 1] == cascade[row - 1][col])
									cout << "\033[31mthe two tiles are identical. swapping changes nothing..\033[0m" << endl;
								else
								{
									temp = cascade[row - 1][col - 1];
									cascade[row - 1][col - 1] = cascade[row - 1][col];
									cascade[row - 1][col] = temp;
									moves--;
								}
							}
							else
								cout << "\033[31musage: s row col u/d/l/r   (example: s 4 2 r)\033[0m" << endl;
						}
						else if (op == "h" || op == "hint")
						{
							if (hints == 0)
								cout << "no hints left!" << endl;
							else
							{
								int currenttiles = 0;
								for (int i = 0; i < 8; i++)
								{
									for (int j = 0; j < 8; j++)
									{
										if (powered[i][j] && !fixed[i][j])
											currenttiles++;
									}
								}
								int besttype = -1, bestrow = -1, bestcol = -1, besttiles = currenttiles;
								bool foundcircuit = false;
								for (int i = 0; i < 8 && !foundcircuit; i++)
								{
									for (int j = 0; j < 8 && !foundcircuit; j++)
									{
										for (int action = 0; action < 3 && !foundcircuit; action++)
										{
											if (fixed[i][j])
												continue;
											int testboard[8][8];
											for (int r = 0; r < 8; r++)
											{
												for (int c = 0; c < 8; c++)
													testboard[r][c] = cascade[r][c];
											}
											bool legal = true;
											if (action == 0)
											{
												if (testboard[i][j] >= 1 && testboard[i][j] <= 4)
													testboard[i][j] = (testboard[i][j] % 4) + 1;
												else if (testboard[i][j] >= 5 && testboard[i][j] <= 8)
													testboard[i][j] = (testboard[i][j] % 4) + 5;
												else if (testboard[i][j] == 9 || testboard[i][j] == 10)
													testboard[i][j] = (testboard[i][j] % 2) + 9;
												else
													legal = false;
											}
											else if (action == 1)
											{
												if (j == 7 || fixed[i][j + 1] || testboard[i][j] == testboard[i][j + 1])
													legal = false;
												else
												{
													int temp = testboard[i][j];
													testboard[i][j] = testboard[i][j + 1];
													testboard[i][j + 1] = temp;
												}
											}
											else if (action == 2)
											{
												if (i == 7 || fixed[i + 1][j] || testboard[i][j] == testboard[i + 1][j])
													legal = false;
												else
												{
													int temp = testboard[i][j];
													testboard[i][j] = testboard[i + 1][j];
													testboard[i + 1][j] = temp;
												}
											}
											if (!legal)
												continue;
											int ntile = 0, ctile = 0, temptile = 0;
											qrow[0] = s_row, qcol[0] = s_col, ntile++;
											bool tpowered[8][8] = { 0 };
											tpowered[s_row][s_col] = 1;
											while (ctile < ntile)
											{
												int row = qrow[ctile], col = qcol[ctile];
												ctile++;
												for (int i = 0; i < 4; i++)
												{
													int nextr = row + r_dir[i], nextc = col + c_dir[i];
													if (nextr < 0 || nextr>7 || nextc < 0 || nextc>7)
														continue;
													if (tpowered[nextr][nextc])
														continue;
													else if (open[testboard[row][col]][i] && open[testboard[nextr][nextc]][(i + 2) % 4])
													{
														tpowered[nextr][nextc] = 1;
														qrow[ntile] = nextr, qcol[ntile] = nextc, ntile++;
													}
												}
											}
											for (int r = 0; r < 8; r++)
											{
												for (int c = 0; c < 8; c++)
												{
													if (tpowered[r][c] && !fixed[r][c])
														temptile++;
												}
											}
											for (int b = 0; b < no_b; b++)
											{
												if (tpowered[brow[b]][bcol[b]])
													foundcircuit = true;
											}
											if (foundcircuit || temptile>besttiles)
											{
												besttype = action;
												bestrow = i;
												bestcol = j;
												besttiles = temptile;
											}
										}
									}
								}
								hints--;
								if (foundcircuit || besttype != -1)
								{
									if (foundcircuit)
										cout << "hint: this move completes a circuit: ";
									else
										cout << "powered tiles can increase from " << currenttiles << " to " << besttiles << "." << endl << "hint: try ";
									if (besttype == 0)
										cout << "r " << bestrow + 1 << " " << bestcol + 1 << endl;
									else if (besttype == 1)
										cout << "s " << bestrow + 1 << " " << bestcol + 1 << " r" << endl;
									else
										cout << "s " << bestrow + 1 << " " << bestcol + 1 << " d" << endl;
								}
								else
								{
									cout << "no single move helps." << endl;
								}
							}
						}
						else if (op == "q" || op == "quit")
						{
							cout << "quit this level ? your score will not be saved. (y / n) :";
							cin >> yorn;
							for (int i = 0; yorn[i] != '\0'; i++)
								yorn[i] = toupper(yorn[i]);
							if ((iter >= 1 || moves == 0) && op != "q" || op != "quit")
								cin.ignore();
						}
						else if (op == "help")
						{
							cout << endl << "commands (capital or small letters both work)" << endl;
							cout << "   r row col          rotate a tile a quarter turn clockwise.example: r 4 2" << endl;
							cout << "	s row col dir      swap a tile with its neighbour u, d, l or r.example : s 4 2 r" << endl;
							cout << "	h                  hint : suggests a good move(limited, does not use a move)" << endl;
							cout << "	help               show this list" << endl;
							cout << "	q                  quit the level(asks to confirm)" << endl << endl;
							cout << "	symbols" << endl;
							cout << "	s = source(energy starts here)     b = battery(connect it to score)" << endl;
							cout << "	| and -= straight wire + = corner, t - junction or cross   * = powered wire" << endl;
							cout << "	yellow = powered.white = connected, no power.red arm = powered but leads nowhere." << endl;
							cout << "	two tiles connect only when both have an arm on the side they share." << endl << endl;
						}
						else
							cout << "\033[31m type a command. help shows the list.\033[0m" << endl;
						if (moves == 0)
						{
							int ntile = 0, ctile = 0;
							cascade[s_row][s_col] = 11;
							qrow[0] = s_row, qcol[0] = s_col, ntile++;
							bool powered[8][8] = { 0 };
							powered[s_row][s_col] = 1;
							while (ctile < ntile)
							{
								int row = qrow[ctile], col = qcol[ctile];
								ctile++;
								for (int i = 0; i < 4; i++)
								{
									int nextr = row + r_dir[i], nextc = col + c_dir[i];
									if (nextr < 0 || nextr>7 || nextc < 0 || nextc>7)
										continue;
									if (powered[nextr][nextc])
										continue;
									else if (open[cascade[row][col]][i] && open[cascade[nextr][nextc]][(i + 2) % 4])
									{
										powered[nextr][nextc] = 1;
										qrow[ntile] = nextr, qcol[ntile] = nextc, ntile++;
									}
								}
							}
							for (int i = 0; i < no_b; i++)
							{
								if (powered[brow[i]][bcol[i]] == 1)
									circuit = 1, pbat++;
							}
						}
					}
					if (circuit || (moves == tmoves&&circuit))
					{
						for (int i = 0; i < 8; i++)
						{
							for (int j = 0; j < 8; j++)
							{
								if (powered[i][j] == 1 && !fixed[i][j])
								{
									int rnum = (rand() % 100) + 1;
									if (rnum < 30)
										cascade[i][j] = 9 + rand() % 2;
									else if (rnum < 65)
										cascade[i][j] = 1 + rand() % 4;
									else if (rnum < 90)
										cascade[i][j] = 5 + rand() % 4;
									else
										cascade[i][j] = 11;
									ptile++;
								}
							}
						}
						if (moves != tmoves)
						{
							score += ptile * 10 * stage + pbat * 100;
							cout << "\033[92mcircuit! stage" << stage << ": " << ptile << " tiles x 10 x" << stage << " + " << pbat << " battery x 100 = " << ptile * 10 * stage + pbat * 100 << "points\033[0m" << endl << endl;
							if ((ptile * 10 * stage + pbat * 100) > points)
								points = ptile * 10 * stage + pbat * 100;
							if (score >= tscores)
							{
								cout << "\033[92m *** level complete! ***\033[0m" << endl;
								cout << "score " << score << " + bonus " << moves * 10 << " (" << moves << "moves left x 10) = " << score + (moves * 10) << endl;
								cout << " moves used : " << tmoves - moves << "   best stage : " << points << " points   cascades : 0" << endl << endl;
								points = 0;
								{
									int totalscores = 0, scoreread[100], levelread[100];
									string nameread[100];
									ifstream read;
									ofstream file, fscores;
									read.open("highscores.txt");
									read >> totalscores;
									read.seekg(3, ios::beg);
									for (int j = 0; j<totalscores; j++)
										(getline(read, nameread[j]), read >> scoreread[j] >> levelread[j]), read.ignore();
									file.open("highscores.txt", ios::out);
									file << totalscores + 1 << endl;
									for (int k = 0; k < totalscores; k++)
										file << nameread[k] << endl << scoreread[k] << " " << levelread[k] << endl;
									file << namet << endl << score + (moves * 10) << " " << static_cast<int>(level[0]) << endl;
									file.close();
								}
								moves = 0;
							}
						}
						ptile = 0, pbat = 0;
					}
					if (moves == 0 && !circuit)
					{
						cout << "\033[31m*** out of moves ***\033[0m" << endl;
						cout << "final score : " << score << " (target was " << tscores << ")" << endl;
						cout << "best stage : " << points << " points   cascades : 0" << endl;
					}
					circuit = false;
				} while (((op != "q" && op != "quit") || (yorn != "y" && yorn != "yes")) && moves > 0 && score < tscores);
			}
			break;
		case 2:
			cout << "\nhow to play" << endl;
			cout << "  the board is an 8 x 8 grid of wire tiles. energy leaves the source s and" << endl;
			cout << "  flows along wires. two tiles connect only when both have an arm on the shared side." << endl;
			cout << "  rotate or swap tiles to build a path from s to a battery b." << endl << endl;
			cout << "  when a battery is powered you complete a circuit:" << endl;
			cout << "    - every powered wire tile is removed and replaced by a new random tile;" << endl;
			cout << "    - points = tiles x 10 x stage multiplier + 100 for each powered battery;" << endl;
			cout << "    - if the new tiles form another circuit, it is a cascade: the next stage" << endl;
			cout << "      scores again with a bigger multiplier (x2, then x3 at most), up to 10 stages." << endl << endl;
			cout << "  each rotate or swap uses one move. hints and help are free." << endl;
			cout << "  reach the target score before your moves run out to win the level." << endl;
			cout << "  moves you have left give a bonus of 10 points each." << endl << endl;
			cout << "commands (capital or small letters both work)" << endl;
			cout << "  r row col          rotate a tile a quarter turn clockwise.   example: r 4 2" << endl;
			cout << "  s row col dir      swap a tile with its neighbour u, d, l or r. example: s 4 2 r" << endl;
			cout << "  h                  hint: suggests a good move (limited, does not use a move)" << endl;
			cout << "  help               show this list" << endl;
			cout << "  q                  quit the level (asks to confirm)" << endl << endl;
			cout << "symbols" << endl;
			cout << "  s = source (energy starts here)     b = battery (connect it to score)" << endl;
			cout << "  | and - = straight wire   + = corner, t-junction or cross   * = powered wire" << endl;
			cout << "  yellow = powered.  white = connected, no power.  red arm = powered but leads nowhere." << endl;
			cout << "  two tiles connect only when both have an arm on the side they share." << endl;
			break;
		case 3:
		{
			int score[100], level[100];
			string name[100], tname;
			ifstream read;
			read.open("highscores.txt");
			if (!read)
				cout << "no highscores" << endl;

			else
			{
				cout << "  highscores" << endl;
				int i = 0, temps, templ;
				read >> i;
				read.seekg(3, ios::beg);
				for (int j = 0; j<i; j++)
					(getline(read, name[j]), read >> score[j] >> level[j]), read.ignore();
				read.close();
				if (i == 0)
					cout << "no highscores yet" << endl;
				for (int j = 0; j <i - 1; j++)
				{
					for (int k = j; k < i; k++)
					{
						if (score[j] < score[k])
						{
							temps = score[j], templ = level[j], tname = name[j];
							score[j] = score[k], level[j] = level[k], name[j] = name[k];
							score[k] = temps, level[k] = templ, name[k] = tname;
						}
					}
				}
				for (int l = 0; l <i&&l<5 && name[l] != "\0"; l++)
				{
					if (l == 0)
						cout << "rank  name\t\t score  level" << endl;
					cout << setw(4) << l + 1 << "  " << left << setw(18) << name[l] << right << setw(5) << score[l] << setw(5) << level[l] << endl;
				}
			}
		}
		break;
		case 0:
			break;
		}
	} while (choice[0] != 0 && iter++ <= 500);
}
