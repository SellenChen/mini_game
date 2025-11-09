#include <Windows.h>
#include<iostream>
#include<graphics.h>
#include<cmath>
#include<conio.h>
#include <vector>
#include <set>
#include <functional>
#include <utility>
#include <algorithm>
#include <gdiplus.h>
#include <unordered_map>
#include <string>
#include <tuple>

#pragma comment(linker, "/subsystem:windows /entry:mainCRTStartup")

using namespace std;

const int BLACK_CHESS = 1;
const int WHITE_CHESS = 2;
const int BOARD_SIZE = 15;
const int GRID_SIZE = 40;
const int MARGIN = 50;  
const int CHESS_RADIUS = 18; 
const int UI_HIGHT = 60;
int board[BOARD_SIZE][BOARD_SIZE] = { 0 };
int boardX = -1, boardY = -1;
IMAGE g_buffer;

void initBoard() {
    boardX = boardY = -1;
	for (int i = 0; i < BOARD_SIZE; i++){
		for (int j = 0; j < BOARD_SIZE; j++){
			board[i][j] = 0;
		}
	}
}

void initWindow() {
    int width = MARGIN * 2 + (BOARD_SIZE - 1) * GRID_SIZE;
    int height = MARGIN * 2 + (BOARD_SIZE - 1) * GRID_SIZE + UI_HIGHT;

    initgraph(width, height);

    g_buffer = IMAGE(width, height);
}

bool checkWin(int x, int y, int color) {
    int count = 0;
    for (int i = max(0, x - 4); i <= min(BOARD_SIZE - 1, x + 4); i++) {
        if (board[i][y] == color) {
            count++;
            if (count >= 5) return true;
        }
        else {
            count = 0;
        }
    }

    count = 0;
    for (int j = max(0, y - 4); j <= min(BOARD_SIZE - 1, y + 4); j++) {
        if (board[x][j] == color) {
            count++;
            if (count >= 5) return true;
        }
        else {
            count = 0;
        }
    }

    count = 0;
    for (int i = -4; i <= 4; i++) {
        int nx = x + i, ny = y + i;
        if (nx >= 0 && nx < BOARD_SIZE && ny >= 0 && ny < BOARD_SIZE) {
            if (board[nx][ny] == color) {
                count++;
                if (count >= 5) return true;
            }
            else {
                count = 0;
            }
        }
    }

    count = 0;
    for (int i = -4; i <= 4; i++) {
        int nx = x + i, ny = y - i;
        if (nx >= 0 && nx < BOARD_SIZE && ny >= 0 && ny < BOARD_SIZE) {
            if (board[nx][ny] == color) {
                count++;
                if (count >= 5) return true;
            }
            else {
                count = 0;
            }
        }
    }

    return false;
}

bool isPlaceLegal(int x, int y) {
    if (x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE) {
        if (board[x][y] == 0) {
            return true;
        }
    }
    return false;
}

void placeChess(int x, int y, int color) {
    board[x][y] = color;
}

void drawBoard() {
    setbkcolor(RGB(210, 180, 140));
    cleardevice();

    setlinecolor(BLACK);
    setlinestyle(PS_SOLID, 2);

    for (int i = 0; i < BOARD_SIZE; i++) {
        int y = MARGIN + i * GRID_SIZE;
        line(MARGIN, y, MARGIN + (BOARD_SIZE - 1) * GRID_SIZE, y);
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        int x = MARGIN + i * GRID_SIZE;
        line(x, MARGIN, x, MARGIN + (BOARD_SIZE - 1) * GRID_SIZE);
    }

    setfillcolor(BLACK);

    int center = BOARD_SIZE / 2;
    solidcircle(MARGIN + center * GRID_SIZE, MARGIN + center * GRID_SIZE, 4);

    int starPositions[4][2] = {
        {3, 3}, {3, 11}, {11, 3}, {11, 11}
    };

    for (int i = 0; i < 4; i++) {
        int x = MARGIN + starPositions[i][0] * GRID_SIZE;
        int y = MARGIN + starPositions[i][1] * GRID_SIZE;
        solidcircle(x, y, 4);
    }
}

void drawChess() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 1) {
                setfillcolor(BLACK);
                solidcircle(MARGIN + i * GRID_SIZE, MARGIN + j * GRID_SIZE, CHESS_RADIUS);
            }
            else if(board[i][j] == 2) {
                setfillcolor(WHITE);
                setlinecolor(BLACK);
                setlinestyle(PS_SOLID, 1);
                solidcircle(MARGIN + i * GRID_SIZE, MARGIN + j * GRID_SIZE, CHESS_RADIUS);
                circle(MARGIN + i * GRID_SIZE, MARGIN + j * GRID_SIZE, CHESS_RADIUS);
            }
            if (i == boardX && j == boardY) {
                setlinecolor(RED);
                setlinestyle(PS_SOLID, 3);
                circle(MARGIN + i * GRID_SIZE, MARGIN + j * GRID_SIZE, CHESS_RADIUS);
            }
        }
    }
}

void drawUI() {

    setfillcolor(RGB(180, 150, 110));
    solidrectangle(0, MARGIN * 2 + (BOARD_SIZE - 1) * GRID_SIZE,
                      MARGIN * 2 + (BOARD_SIZE - 1) * GRID_SIZE,
                      MARGIN * 2 + (BOARD_SIZE - 1) * GRID_SIZE + UI_HIGHT);
}

void beginDraw() {
    SetWorkingImage(&g_buffer);
}

void endDraw() {
    SetWorkingImage(NULL);
    putimage(0, 0, &g_buffer);
}

void getUserPlace() {
    if (MouseHit()) {
        MOUSEMSG msg = GetMouseMsg();

        if (msg.uMsg == WM_LBUTTONDOWN) {
            boardX = (msg.x - MARGIN + GRID_SIZE / 2) / GRID_SIZE;
            boardY = (msg.y - MARGIN + GRID_SIZE / 2) / GRID_SIZE;
        }
    }
}

void getAIPlaceDiff_1(int aiColor) {
    using namespace std;

    int opponentColor = 3 - aiColor;

    // 改进的评估函数，更好地处理斜线
    auto evaluatePattern = [](int self, int opponent, int empty, bool isDoubleOpen, bool hasBlock) -> int {
        if (opponent > 0 && self > 0) return 0;

        // 胜利条件
        if (self == 5) return 10000000;
        if (opponent == 5) return -9000000;

        // 活棋型（两端都开放）
        if (isDoubleOpen) {
            if (self == 4) return 100000;     // 活四
            if (self == 3) return 10000;      // 活三
            if (self == 2) return 1000;       // 活二
            if (self == 1) return 100;        // 活一
        }
        // 冲棋型（一端开放）
        else {
            if (self == 4) return 50000;      // 冲四
            if (self == 3) return 3000;       // 冲三
            if (self == 2) return 300;        // 冲二
        }

        // 特殊威胁模式
        if (isDoubleOpen && self == 3 && empty >= 2) {
            return 15000; // 双活三
        }

        // 对手威胁
        if (opponent == 4) return -80000;     // 对手四
        if (opponent == 3 && isDoubleOpen) return -15000; // 对手活三
        if (opponent == 3) return -5000;      // 对手冲三

        return 0;
        };

    // 改进的评估函数 - 特别加强斜线检测
    auto advancedEvaluate = [&](int color) -> int {
        int score = 0;
        int directions[4][2] = { {1,0}, {0,1}, {1,1}, {1,-1} }; // 水平、垂直、两个斜线

        // 中心控制分数
        int center = BOARD_SIZE / 2;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == color) {
                    int distanceFromCenter = abs(i - center) + abs(j - center);
                    score += (BOARD_SIZE - distanceFromCenter) * 10;
                }
            }
        }

        // 改进的模式识别 - 特别关注斜线
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == 0) continue; // 只评估已有棋子的位置

                for (int d = 0; d < 4; d++) {
                    int dx = directions[d][0], dy = directions[d][1];

                    // 检查这个方向上的连续棋子
                    int countSelf = 0, countOpponent = 0;
                    int consecutiveSelf = 0, consecutiveOpponent = 0;

                    // 向两个方向扩展检查
                    for (int dir = -1; dir <= 1; dir += 2) {
                        int currentSelf = 0, currentOpponent = 0;
                        bool blocked = false;

                        for (int k = 1; k <= 4; k++) {
                            int ni = i + dx * k * dir, nj = j + dy * k * dir;
                            if (ni < 0 || ni >= BOARD_SIZE || nj < 0 || nj >= BOARD_SIZE) {
                                blocked = true;
                                break;
                            }

                            if (board[ni][nj] == color) {
                                currentSelf++;
                                if (dir == 1) consecutiveSelf++;
                            }
                            else if (board[ni][nj] == 3 - color) {
                                currentOpponent++;
                                if (dir == 1) consecutiveOpponent++;
                                blocked = true;
                                break;
                            }
                            else {
                                break; // 遇到空位停止
                            }
                        }

                        countSelf += currentSelf;
                        countOpponent += currentOpponent;
                    }

                    // 计算总连续数（包括当前位置）
                    int totalSelf = consecutiveSelf + consecutiveOpponent == 0 ? 1 : 0;
                    int totalOpponent = consecutiveOpponent + consecutiveSelf == 0 ? 1 : 0;

                    // 检查开放性
                    bool leftOpen = false, rightOpen = false;

                    // 检查左侧
                    int left_i = i - dx, left_j = j - dy;
                    if (left_i >= 0 && left_i < BOARD_SIZE && left_j >= 0 && left_j < BOARD_SIZE &&
                        board[left_i][left_j] == 0) {
                        leftOpen = true;
                    }

                    // 检查右侧  
                    int right_i = i + dx * (consecutiveSelf + 1), right_j = j + dy * (consecutiveSelf + 1);
                    if (right_i >= 0 && right_i < BOARD_SIZE && right_j >= 0 && right_j < BOARD_SIZE &&
                        board[right_i][right_j] == 0) {
                        rightOpen = true;
                    }

                    bool isDoubleOpen = leftOpen && rightOpen;

                    // 特别加强斜线威胁的权重
                    int directionMultiplier = (d >= 2) ? 2 : 1; // 斜线方向权重加倍

                    score += evaluatePattern(totalSelf, totalOpponent, 0, isDoubleOpen, false) * directionMultiplier;
                }
            }
        }

        return score;
        };

    // 紧急检查：立即获胜或阻止对手获胜 - 加强斜线检查
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] != 0) continue;

            // 检查AI立即获胜
            board[i][j] = aiColor;
            if (checkWin(i, j, aiColor)) {
                board[i][j] = 0;
                boardX = i;
                boardY = j;
                return;
            }
            board[i][j] = 0;

            // 检查对手立即获胜 - 特别关注斜线
            board[i][j] = opponentColor;
            if (checkWin(i, j, opponentColor)) {
                board[i][j] = 0;
                boardX = i;
                boardY = j;
                return;
            }
            board[i][j] = 0;
        }
    }

    // 改进的威胁检测 - 特别加强斜线威胁检测
    auto detectThreats = [&](int color) -> vector<pair<int, int>> {
        vector<pair<int, int>> threats;
        int directions[4][2] = { {1,0}, {0,1}, {1,1}, {1,-1} };

        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] != 0) continue;

                // 模拟落子
                board[i][j] = color;

                // 检查所有方向的威胁
                for (int d = 0; d < 4; d++) {
                    int dx = directions[d][0], dy = directions[d][1];

                    // 检查这个方向
                    int count = 1; // 包括当前落子

                    // 正向检查
                    for (int k = 1; k <= 4; k++) {
                        int ni = i + dx * k, nj = j + dy * k;
                        if (ni < 0 || ni >= BOARD_SIZE || nj < 0 || nj >= BOARD_SIZE) break;
                        if (board[ni][nj] == color) count++;
                        else break;
                    }

                    // 反向检查
                    for (int k = 1; k <= 4; k++) {
                        int ni = i - dx * k, nj = j - dy * k;
                        if (ni < 0 || ni >= BOARD_SIZE || nj < 0 || nj >= BOARD_SIZE) break;
                        if (board[ni][nj] == color) count++;
                        else break;
                    }

                    // 检查威胁条件
                    if (count >= 4) {
                        // 检查这个威胁是否是新发现的
                        bool alreadyFound = false;
                        for (auto& threat : threats) {
                            if (threat.first == i && threat.second == j) {
                                alreadyFound = true;
                                break;
                            }
                        }
                        if (!alreadyFound) {
                            threats.push_back({ i, j });
                        }
                    }
                }

                board[i][j] = 0;
            }
        }

        return threats;
        };

    // 检查多重威胁 - 优先处理斜线威胁
    vector<pair<int, int>> aiThreats = detectThreats(aiColor);
    if (!aiThreats.empty()) {
        boardX = aiThreats[0].first;
        boardY = aiThreats[0].second;
        return;
    }

    vector<pair<int, int>> opponentThreats = detectThreats(opponentColor);
    if (!opponentThreats.empty()) {
        // 优先选择能阻断斜线威胁的位置
        for (auto& threat : opponentThreats) {
            int i = threat.first, j = threat.second;

            // 检查这个威胁点是否在斜线方向上
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    if (dx == 0 && dy == 0) continue;
                    int ni = i + dx, nj = j + dy;
                    if (ni >= 0 && ni < BOARD_SIZE && nj >= 0 && nj < BOARD_SIZE &&
                        board[ni][nj] == opponentColor) {
                        // 检查是否是斜线方向
                        if (abs(dx) == 1 && abs(dy) == 1) {
                            boardX = i;
                            boardY = j;
                            return;
                        }
                    }
                }
            }
        }

        // 如果没有斜线威胁，选择第一个威胁点
        boardX = opponentThreats[0].first;
        boardY = opponentThreats[0].second;
        return;
    }

    // 智能移动生成 - 特别关注斜线发展
    auto generateSmartMoves = [&]() -> vector<pair<int, int>> {
        set<pair<int, int>> candidateSet;
        vector<tuple<int, int, int>> scoredCandidates; // score, i, j

        int stoneCount = 0;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] != 0) stoneCount++;
            }
        }

        // 开局策略
        if (stoneCount <= 1) {
            int center = BOARD_SIZE / 2;
            vector<pair<int, int>> goodStarts = {
                {center, center}, {center - 1, center - 1}, {center + 1, center + 1},
                {center - 1, center + 1}, {center + 1, center - 1}
            };

            for (auto pos : goodStarts) {
                if (pos.first >= 0 && pos.first < BOARD_SIZE &&
                    pos.second >= 0 && pos.second < BOARD_SIZE &&
                    board[pos.first][pos.second] == 0) {
                    candidateSet.insert(pos);
                }
            }
        }

        // 基于棋盘状态的候选生成
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] != 0) {
                    int range = (stoneCount < 10) ? 2 : 1;
                    if (stoneCount > 30) range = 1;

                    for (int dx = -range; dx <= range; dx++) {
                        for (int dy = -range; dy <= range; dy++) {
                            if (dx == 0 && dy == 0) continue;

                            int ni = i + dx, nj = j + dy;
                            if (ni >= 0 && ni < BOARD_SIZE && nj >= 0 && nj < BOARD_SIZE &&
                                board[ni][nj] == 0) {

                                int score = 0;

                                // 中心偏好
                                int center = BOARD_SIZE / 2;
                                score += 15 - (abs(ni - center) + abs(nj - center));

                                // 连接性分数 - 特别奖励斜线连接
                                for (int ddx = -1; ddx <= 1; ddx++) {
                                    for (int ddy = -1; ddy <= 1; ddy++) {
                                        if (ddx == 0 && ddy == 0) continue;
                                        int nni = ni + ddx, nnj = nj + ddy;
                                        if (nni >= 0 && nni < BOARD_SIZE && nnj >= 0 && nnj < BOARD_SIZE) {
                                            if (board[nni][nnj] == aiColor) {
                                                score += (abs(ddx) == 1 && abs(ddy) == 1) ? 15 : 10; // 斜线连接得分更高
                                            }
                                            else if (board[nni][nnj] == opponentColor) {
                                                score += (abs(ddx) == 1 && abs(ddy) == 1) ? 8 : 5; // 斜线防守得分更高
                                            }
                                        }
                                    }
                                }

                                // 评估这个位置的潜力
                                board[ni][nj] = aiColor;
                                score += advancedEvaluate(aiColor) / 100;
                                board[ni][nj] = 0;

                                scoredCandidates.push_back({ score, ni, nj });
                                candidateSet.insert({ ni, nj });
                            }
                        }
                    }
                }
            }
        }

        // 按分数排序
        sort(scoredCandidates.rbegin(), scoredCandidates.rend());
        vector<pair<int, int>> result;

        int limit = min(20, (int)scoredCandidates.size());
        for (int i = 0; i < limit; i++) {
            result.push_back({ get<1>(scoredCandidates[i]), get<2>(scoredCandidates[i]) });
        }

        return result;
        };

    // 改进的Minimax搜索
    function<int(int, int, int, int, int, bool)> minimax =
        [&](int depth, int alpha, int beta, int player, int maxDepth, bool isMaximizing) -> int {

        if (depth >= maxDepth) {
            return advancedEvaluate(aiColor);
        }

        vector<pair<int, int>> moves = generateSmartMoves();
        if (moves.empty()) return 0;

        int moveLimit = min(12, (int)moves.size());

        if (isMaximizing) {
            int bestValue = -100000000;
            for (int idx = 0; idx < moveLimit; idx++) {
                int i = moves[idx].first, j = moves[idx].second;

                board[i][j] = player;

                if (checkWin(i, j, player)) {
                    board[i][j] = 0;
                    return 1000000 - depth;
                }

                int value = minimax(depth + 1, alpha, beta, 3 - player, maxDepth, false);
                board[i][j] = 0;

                bestValue = max(bestValue, value);
                alpha = max(alpha, bestValue);
                if (beta <= alpha) break;
            }
            return bestValue;
        }
        else {
            int bestValue = 100000000;
            for (int idx = 0; idx < moveLimit; idx++) {
                int i = moves[idx].first, j = moves[idx].second;

                board[i][j] = player;

                if (checkWin(i, j, player)) {
                    board[i][j] = 0;
                    return -1000000 + depth;
                }

                int value = minimax(depth + 1, alpha, beta, 3 - player, maxDepth, true);
                board[i][j] = 0;

                bestValue = min(bestValue, value);
                beta = min(beta, bestValue);
                if (beta <= alpha) break;
            }
            return bestValue;
        }
        };

    // 主搜索逻辑
    vector<pair<int, int>> moves = generateSmartMoves();
    if (moves.empty()) {
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == 0) {
                    boardX = i;
                    boardY = j;
                    return;
                }
            }
        }
    }

    // 动态搜索深度
    int stoneCount = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] != 0) stoneCount++;
        }
    }

    int maxDepth;
    if (stoneCount < 8) maxDepth = 4;
    else if (stoneCount < 25) maxDepth = 5;
    else maxDepth = 6;

    maxDepth = min(maxDepth, 6);

    int bestScore = -100000000;
    pair<int, int> bestMove = moves[0];

    int searchLimit = min(10, (int)moves.size());

    for (int idx = 0; idx < searchLimit; idx++) {
        int i = moves[idx].first, j = moves[idx].second;

        board[i][j] = aiColor;

        if (checkWin(i, j, aiColor)) {
            board[i][j] = 0;
            boardX = i;
            boardY = j;
            return;
        }

        int score = minimax(0, -100000000, 100000000, opponentColor, maxDepth, false);
        board[i][j] = 0;

        if (score > bestScore) {
            bestScore = score;
            bestMove = { i, j };
        }
    }

    boardX = bestMove.first;
    boardY = bestMove.second;
}

void getAIPlaceDiff_2(int aiColor) {
    int opponentColor = 3 - aiColor;

    DWORD startTime = GetTickCount();

    // 根据棋盘状态确定时间限制
    int stoneCount = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] != 0) stoneCount++;
        }
    }

    DWORD timeLimit = (stoneCount < 10) ? 5000 : 15000;

    // 检查是否超时
    auto checkTimeout = [&]() -> bool {
        DWORD currentTime = GetTickCount();
        DWORD elapsed = currentTime - startTime;
        return elapsed > timeLimit;
        };

    // 高级评估函数
    auto advancedEvaluatePattern = [](int self, int opponent, bool isDoubleOpen,
        int patternType, int direction, bool isDefense) -> long long {
            if (opponent > 0 && self > 0) return 0;

            // 胜利条件 - 最高优先级
            if (self == 5) return 1000000000LL;
            if (opponent == 5) return -1000000000LL;

            // 防守权重加强
            if (isDefense) {
                if (opponent == 4) {
                    if (isDoubleOpen) return -800000LL;  // 对手活四
                    return -600000LL;                    // 对手冲四
                }
                if (opponent == 3) {
                    if (isDoubleOpen) return -150000LL;  // 对手活三
                    return -50000LL;                     // 对手冲三
                }
                if (opponent == 2 && isDoubleOpen) return -10000LL; // 对手活二
            }

            // 活棋型
            if (isDoubleOpen) {
                if (self == 4) return 500000LL;      // 活四
                if (self == 3) {
                    if (patternType == 1) return 80000LL;  // 跳活三
                    return 60000LL;                        // 活三
                }
                if (self == 2) return 8000LL;        // 活二
                if (self == 1) return 200LL;         // 活一
            }
            else {
                // 冲棋型
                if (self == 4) return 250000LL;      // 冲四
                if (self == 3) return 20000LL;       // 冲三
                if (self == 2) return 1500LL;        // 冲二
            }

            // 特殊棋形
            if (patternType == 2) { // 双三
                return 100000LL;
            }
            if (patternType == 3) { // 四三
                return 600000LL;
            }

            // 方向权重 - 斜线更重要
            int dirMultiplier = (direction >= 2) ? 2 : 1;
            return self * 15 * dirMultiplier;
        };

    // 深度棋盘评估 - 分析所有可能的威胁和机会
    auto deepBoardEvaluation = [&](int color) -> long long {
        long long totalScore = 0;
        int directions[4][2] = { {1,0}, {0,1}, {1,1}, {1,-1} };

        // 基础位置价值
        int center = BOARD_SIZE / 2;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == color) {
                    // 中心控制
                    int distanceFromCenter = abs(i - center) + abs(j - center);
                    totalScore += (BOARD_SIZE - distanceFromCenter) * 10;
                }
            }
        }

        // 深度模式识别
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] != 0) {
                    int currentColor = board[i][j];
                    bool isAI = (currentColor == color);

                    for (int d = 0; d < 4; d++) {
                        int dx = directions[d][0], dy = directions[d][1];

                        // 分析这个方向的连续棋子
                        int count = 1;
                        bool leftOpen = false, rightOpen = false;
                        int patternType = 0;

                        // 正向检查
                        int consecutive = 1;
                        for (int k = 1; k <= 4; k++) {
                            int ni = i + dx * k, nj = j + dy * k;
                            if (ni < 0 || ni >= BOARD_SIZE || nj < 0 || nj >= BOARD_SIZE) break;
                            if (board[ni][nj] == currentColor) {
                                count++;
                                consecutive++;
                            }
                            else {
                                if (board[ni][nj] == 0) rightOpen = true;
                                break;
                            }
                        }

                        // 反向检查
                        for (int k = 1; k <= 4; k++) {
                            int ni = i - dx * k, nj = j - dy * k;
                            if (ni < 0 || ni >= BOARD_SIZE || nj < 0 || nj >= BOARD_SIZE) break;
                            if (board[ni][nj] == currentColor) {
                                count++;
                            }
                            else {
                                if (board[ni][nj] == 0) leftOpen = true;
                                break;
                            }
                        }

                        // 检查跳棋模式
                        if (count == 3) {
                            // 检查跳活三
                            for (int k = 1; k <= 2; k++) {
                                int ni = i + dx * k * 2, nj = j + dy * k * 2;
                                if (ni >= 0 && ni < BOARD_SIZE && nj >= 0 && nj < BOARD_SIZE &&
                                    board[ni][nj] == currentColor) {
                                    patternType = 1; // 跳活三
                                    break;
                                }
                            }
                        }

                        bool isDoubleOpen = leftOpen && rightOpen;
                        bool isDefense = !isAI;

                        totalScore += advancedEvaluatePattern(
                            isAI ? count : 0,
                            isAI ? 0 : count,
                            isDoubleOpen, patternType, d, isDefense);
                    }
                }
            }
        }

        return totalScore;
        };

    // 紧急检查 - 最高优先级
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] != 0) continue;

            // AI立即胜利
            board[i][j] = aiColor;
            if (checkWin(i, j, aiColor)) {
                board[i][j] = 0;
                boardX = i;
                boardY = j;
                return;
            }
            board[i][j] = 0;

            // 对手立即胜利
            board[i][j] = opponentColor;
            if (checkWin(i, j, opponentColor)) {
                board[i][j] = 0;
                boardX = i;
                boardY = j;
                return;
            }
            board[i][j] = 0;
        }
    }

    // 高级威胁检测 - 检测多重威胁
    auto advancedThreatDetection = [&](int color) -> vector<pair<int, int>> {
        vector<pair<int, int>> criticalMoves;
        vector<tuple<long long, int, int>> scoredThreats;
        int directions[4][2] = { {1,0}, {0,1}, {1,1}, {1,-1} };

        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] != 0) continue;

                long long threatScore = 0;

                // 模拟落子
                board[i][j] = color;

                // 检查是否形成多个威胁
                int liveThrees = 0, liveFours = 0;
                int doubleThrees = 0, doubleFours = 0;

                for (int d = 0; d < 4; d++) {
                    int dx = directions[d][0], dy = directions[d][1];

                    for (int dir = -1; dir <= 1; dir += 2) {
                        int count = 1;
                        bool leftOpen = false, rightOpen = false;

                        // 正向计数
                        for (int k = 1; k <= 4; k++) {
                            int ni = i + dx * k * dir, nj = j + dy * k * dir;
                            if (ni < 0 || ni >= BOARD_SIZE || nj < 0 || nj >= BOARD_SIZE) break;
                            if (board[ni][nj] == color) count++;
                            else {
                                if (board[ni][nj] == 0) rightOpen = true;
                                break;
                            }
                        }

                        // 反向计数
                        for (int k = 1; k <= 4; k++) {
                            int ni = i - dx * k * dir, nj = j - dy * k * dir;
                            if (ni < 0 || ni >= BOARD_SIZE || nj < 0 || nj >= BOARD_SIZE) break;
                            if (board[ni][nj] == color) count++;
                            else {
                                if (board[ni][nj] == 0) leftOpen = true;
                                break;
                            }
                        }

                        bool isDoubleOpen = leftOpen && rightOpen;

                        if (count >= 4 && isDoubleOpen) liveFours++;
                        else if (count == 3 && isDoubleOpen) liveThrees++;
                    }
                }

                // 计算复合威胁
                if (liveFours >= 1) threatScore += 500000LL;
                if (liveThrees >= 2) threatScore += 300000LL;
                if (liveFours >= 2) threatScore += 1000000LL; // 双四必胜

                board[i][j] = 0;

                if (threatScore > 0) {
                    scoredThreats.push_back(make_tuple(threatScore, i, j));
                }
            }
        }

        // 按威胁分数排序
        sort(scoredThreats.rbegin(), scoredThreats.rend());
        for (auto& threat : scoredThreats) {
            criticalMoves.push_back({ get<1>(threat), get<2>(threat) });
        }

        return criticalMoves;
        };

    // 检查AI的必胜威胁
    vector<pair<int, int>> aiCriticalMoves = advancedThreatDetection(aiColor);
    if (!aiCriticalMoves.empty()) {
        boardX = aiCriticalMoves[0].first;
        boardY = aiCriticalMoves[0].second;
        return;
    }

    // 检查对手的致命威胁
    vector<pair<int, int>> opponentCriticalMoves = advancedThreatDetection(opponentColor);
    if (!opponentCriticalMoves.empty()) {
        boardX = opponentCriticalMoves[0].first;
        boardY = opponentCriticalMoves[0].second;
        return;
    }

    // 深度候选点生成 - 考虑全局战略
    auto deepCandidateGeneration = [&]() -> vector<pair<int, int>> {
        set<pair<int, int>> candidateSet;
        vector<tuple<long long, int, int>> scoredCandidates;

        // 开局策略 - 优先中心和控制点
        if (stoneCount <= 2) {
            int center = BOARD_SIZE / 2;
            vector<pair<int, int>> strategicPoints = {
                {center, center}, {center - 1, center - 1}, {center + 1, center + 1},
                {center - 1, center}, {center + 1, center}, {center, center - 1}, {center, center + 1},
                {center - 1, center + 1}, {center + 1, center - 1}
            };

            for (auto point : strategicPoints) {
                if (point.first >= 0 && point.first < BOARD_SIZE &&
                    point.second >= 0 && point.second < BOARD_SIZE &&
                    board[point.first][point.second] == 0) {
                    // 开局中心点高分
                    long long score = (point.first == center && point.second == center) ? 2000 : 1000;
                    scoredCandidates.push_back(make_tuple(score, point.first, point.second));
                    candidateSet.insert(point);
                }
            }
        }
        else {
            // 全局候选点搜索 - 加强深度分析
            for (int i = 0; i < BOARD_SIZE; i++) {
                for (int j = 0; j < BOARD_SIZE; j++) {
                    if (board[i][j] == 0) {
                        long long score = 0;

                        // 基础位置分数 - 加强中心偏好
                        int center = BOARD_SIZE / 2;
                        int distanceFromCenter = abs(i - center) + abs(j - center);
                        score += 200 - distanceFromCenter * 15;

                        // 边缘惩罚
                        if (i <= 1 || i >= BOARD_SIZE - 2 || j <= 1 || j >= BOARD_SIZE - 2) {
                            score -= 150;
                        }

                        // 连接潜力分析 - 深度评估
                        for (int dx = -2; dx <= 2; dx++) {
                            for (int dy = -2; dy <= 2; dy++) {
                                if (dx == 0 && dy == 0) continue;
                                int ni = i + dx, nj = j + dy;
                                if (ni >= 0 && ni < BOARD_SIZE && nj >= 0 && nj < BOARD_SIZE) {
                                    if (board[ni][nj] == aiColor) {
                                        score += (abs(dx) == 1 && abs(dy) == 1) ? 60 : 40;
                                    }
                                    else if (board[ni][nj] == opponentColor) {
                                        // 防守价值 - 靠近对手棋子有防守价值
                                        score += (abs(dx) == 1 && abs(dy) == 1) ? 80 : 50;
                                    }
                                }
                            }
                        }

                        // 深度潜力评估 - 模拟落子分析
                        board[i][j] = aiColor;
                        score += deepBoardEvaluation(aiColor) / 100;
                        board[i][j] = 0;

                        // 对手威胁响应 - 深度分析
                        board[i][j] = opponentColor;
                        score -= deepBoardEvaluation(opponentColor) / 80;
                        board[i][j] = 0;

                        scoredCandidates.push_back(make_tuple(score, i, j));
                        candidateSet.insert({ i, j });
                    }
                }
            }
        }

        // 如果候选点太少，添加一些合理位置
        if (candidateSet.size() < 8) {
            int center = BOARD_SIZE / 2;
            for (int i = max(1, center - 3); i <= min(BOARD_SIZE - 2, center + 3); i++) {
                for (int j = max(1, center - 3); j <= min(BOARD_SIZE - 2, center + 3); j++) {
                    if (board[i][j] == 0 && !candidateSet.count({ i, j })) {
                        long long score = 100;
                        // 避免过于边缘
                        if (i <= 2 || i >= BOARD_SIZE - 3 || j <= 2 || j >= BOARD_SIZE - 3) {
                            score = 50;
                        }
                        scoredCandidates.push_back(make_tuple(score, i, j));
                        candidateSet.insert({ i, j });
                    }
                }
            }
        }

        // 按分数排序并返回
        sort(scoredCandidates.rbegin(), scoredCandidates.rend());
        vector<pair<int, int>> result;

        int limit = min(20, (int)scoredCandidates.size());
        for (int i = 0; i < limit; i++) {
            result.push_back({ get<1>(scoredCandidates[i]), get<2>(scoredCandidates[i]) });
        }

        return result;
        };

    // 深度Minimax搜索 with 迭代加深和转置表
    unordered_map<string, long long> transpositionTable;

    function<long long(int, long long, long long, int, int, bool, bool)> deepMinimax =
        [&](int depth, long long alpha, long long beta, int player, int maxDepth,
            bool isMaximizing, bool useTimeLimit) -> long long {

                // 检查时间限制
                if (useTimeLimit && checkTimeout()) {
                    return 0;
                }

                // 生成棋盘哈希（简化版）
                string boardHash = "";
                for (int i = 0; i < BOARD_SIZE && i < 5; i++) {
                    for (int j = 0; j < BOARD_SIZE && j < 5; j++) {
                        boardHash += to_string(board[i][j]);
                    }
                }
                boardHash += to_string(player) + to_string(depth);

                // 检查转置表
                if (transpositionTable.find(boardHash) != transpositionTable.end()) {
                    return transpositionTable[boardHash];
                }

                // 叶子节点评估
                if (depth >= maxDepth) {
                    long long eval = deepBoardEvaluation(aiColor);
                    transpositionTable[boardHash] = eval;
                    return eval;
                }

                vector<pair<int, int>> moves = deepCandidateGeneration();
                if (moves.empty()) {
                    long long eval = deepBoardEvaluation(aiColor);
                    transpositionTable[boardHash] = eval;
                    return eval;
                }

                // 动态移动限制 - 根据深度调整
                int moveLimit;
                if (depth == 0) moveLimit = min(12, (int)moves.size());
                else if (depth == 1) moveLimit = min(10, (int)moves.size());
                else if (depth == 2) moveLimit = min(8, (int)moves.size());
                else moveLimit = min(6, (int)moves.size());

                if (isMaximizing) {
                    long long bestValue = -10000000000LL;
                    for (int idx = 0; idx < moveLimit; idx++) {
                        if (useTimeLimit && checkTimeout()) break;

                        int i = moves[idx].first, j = moves[idx].second;
                        board[i][j] = player;

                        // 胜利检查
                        if (checkWin(i, j, player)) {
                            board[i][j] = 0;
                            transpositionTable[boardHash] = 1000000LL - depth * 1000LL;
                            return 1000000LL - depth * 1000LL;
                        }

                        long long value = deepMinimax(depth + 1, alpha, beta, 3 - player,
                            maxDepth, false, useTimeLimit);
                        board[i][j] = 0;

                        if (value > bestValue) {
                            bestValue = value;
                        }
                        if (bestValue > alpha) {
                            alpha = bestValue;
                        }
                        if (beta <= alpha) {
                            break;
                        }
                    }
                    transpositionTable[boardHash] = bestValue;
                    return bestValue;
                }
                else {
                    long long bestValue = 10000000000LL;
                    for (int idx = 0; idx < moveLimit; idx++) {
                        if (useTimeLimit && checkTimeout()) break;

                        int i = moves[idx].first, j = moves[idx].second;
                        board[i][j] = player;

                        if (checkWin(i, j, player)) {
                            board[i][j] = 0;
                            transpositionTable[boardHash] = -1000000LL + depth * 1000LL;
                            return -1000000LL + depth * 1000LL;
                        }

                        long long value = deepMinimax(depth + 1, alpha, beta, 3 - player,
                            maxDepth, true, useTimeLimit);
                        board[i][j] = 0;

                        if (value < bestValue) {
                            bestValue = value;
                        }
                        if (bestValue < beta) {
                            beta = bestValue;
                        }
                        if (beta <= alpha) {
                            break;
                        }
                    }
                    transpositionTable[boardHash] = bestValue;
                    return bestValue;
                }
        };

    // 深度迭代加深搜索
    auto deepIterativeSearch = [&](const vector<pair<int, int>>& moves) -> pair<int, int> {
        long long bestScore = -10000000000LL;
        pair<int, int> bestMove = moves[0];

        // 根据棋盘状态确定基础搜索深度
        int baseDepth;
        if (stoneCount < 8) baseDepth = 6;       // 开局：深度6
        else if (stoneCount < 20) baseDepth = 7; // 中局：深度7
        else if (stoneCount < 40) baseDepth = 8; // 中残局：深度8
        else baseDepth = 9;                      // 残局：深度9

        // 迭代加深搜索
        for (int currentDepth = 4; currentDepth <= baseDepth; currentDepth++) {
            if (checkTimeout()) break;

            long long currentBestScore = -10000000000LL;
            pair<int, int> currentBestMove = bestMove;

            int searchLimit = min(10, (int)moves.size());

            for (int idx = 0; idx < searchLimit; idx++) {
                if (checkTimeout()) break;

                int i = moves[idx].first, j = moves[idx].second;

                board[i][j] = aiColor;

                // 立即胜利检查
                if (checkWin(i, j, aiColor)) {
                    board[i][j] = 0;
                    return make_pair(i, j);
                }

                // 清空转置表开始新深度搜索
                transpositionTable.clear();

                long long score = deepMinimax(0, -10000000000LL, 10000000000LL,
                    opponentColor, currentDepth, false, true);
                board[i][j] = 0;

                if (score > currentBestScore) {
                    currentBestScore = score;
                    currentBestMove = make_pair(i, j);
                }
            }

            // 更新最佳走法
            if (currentBestScore > bestScore) {
                bestScore = currentBestScore;
                bestMove = currentBestMove;
            }
        }

        return bestMove;
        };

    // 主搜索逻辑
    vector<pair<int, int>> moves = deepCandidateGeneration();
    if (moves.empty()) {
        // 紧急回退
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == 0) {
                    boardX = i;
                    boardY = j;
                    return;
                }
            }
        }
    }

    // 执行深度迭代搜索
    auto bestMove = deepIterativeSearch(moves);
    boardX = bestMove.first;
    boardY = bestMove.second;
}

void pvpMode() {
    initBoard();
    int currentcolor = BLACK_CHESS;

    while (true) {
        beginDraw();
        drawBoard();
        drawChess();
        drawUI();

        settextcolor(currentcolor == BLACK_CHESS ? BLACK : WHITE);
        setbkmode(TRANSPARENT);
        settextstyle(30, 0, _T("宋体"));

        int textWidth = 120;
        int textHeight = 30;
        int windowWidth = MARGIN * 2 + (BOARD_SIZE - 1) * GRID_SIZE;
        int windowHeight = MARGIN * 2 + (BOARD_SIZE - 1) * GRID_SIZE + UI_HIGHT;
        int textX = (windowWidth - textWidth) / 2;
        int textY = windowHeight - UI_HIGHT + (UI_HIGHT - textHeight) / 2;

        if (currentcolor == BLACK_CHESS) {
            outtextxy(textX, textY, _T("轮到黑方"));
        }
        else {
            outtextxy(textX, textY, _T("轮到白方"));
        }
        endDraw();

        while (true) {
            getUserPlace();
            if (isPlaceLegal(boardX, boardY)) {
                break;
            }
        }

        placeChess(boardX, boardY, currentcolor);

        if (checkWin(boardX, boardY, currentcolor)) {
            beginDraw();
            drawBoard();
            drawChess();
            drawUI();
            endDraw();
            break;
        }

        currentcolor = 3 - currentcolor;
        Sleep(10);
    }

    beginDraw();

    drawBoard();
    drawChess();
    drawUI();

    settextcolor(currentcolor == BLACK_CHESS ? BLACK : WHITE);
    setbkmode(TRANSPARENT);
    settextstyle(30, 0, _T("宋体"));

    int textWidth = 120;
    int textHeight = 30;
    int windowWidth = MARGIN * 2 + (BOARD_SIZE - 1) * GRID_SIZE;
    int windowHeight = MARGIN * 2 + (BOARD_SIZE - 1) * GRID_SIZE + UI_HIGHT;
    int textX = (windowWidth - textWidth) / 2;
    int textY = windowHeight - UI_HIGHT + (UI_HIGHT - textHeight) / 2;

    if (currentcolor == BLACK_CHESS) {
        outtextxy(textX, textY, _T("黑方胜利!   空格键回主菜单"));
    }
    else {
        outtextxy(textX, textY, _T("白方胜利!   空格键回主菜单"));
    }
    endDraw();

    ExMessage msg;
    getmessage(&msg, EX_KEY);
    return;
}

void pveMode() {
    initBoard();
    int currentcolor = BLACK_CHESS;
    int usercollor = BLACK_CHESS;
    int aidiff = 1;

    beginDraw();

    drawBoard();
    drawChess();
    drawUI();

    settextcolor(currentcolor == BLACK_CHESS ? BLACK : WHITE);
    setbkmode(TRANSPARENT);
    settextstyle(30, 0, _T("宋体"));

    int textWidth = 120;
    int textHeight = 30;
    int windowWidth = MARGIN * 2 + (BOARD_SIZE - 1) * GRID_SIZE;
    int windowHeight = MARGIN * 2 + (BOARD_SIZE - 1) * GRID_SIZE + UI_HIGHT;
    int textX = (windowWidth - textWidth) / 2 - 100;
    int textY = windowHeight - UI_HIGHT + (UI_HIGHT - textHeight) / 2;

    outtextxy(textX, textY, _T("按Z选择黑方，X选择白方"));

    endDraw();

    while (true) {
        ExMessage msg;
        if (peekmessage(&msg, EX_KEY)) {
            if (msg.vkcode == 'Z' || msg.vkcode == 'z') {
                usercollor = BLACK_CHESS;
                break;
            }
            else if (msg.vkcode == 'X' || msg.vkcode == 'x') {
                usercollor = WHITE_CHESS;
                break;
            }
        }
    }

    beginDraw();

    drawBoard();
    drawChess();
    drawUI();

    settextcolor(currentcolor == BLACK_CHESS ? BLACK : WHITE);
    setbkmode(TRANSPARENT);
    settextstyle(30, 0, _T("宋体"));

    outtextxy(textX, textY, _T("按数字选难度，1或2"));

    endDraw();

    while (true) {
        ExMessage msg;
        if (peekmessage(&msg, EX_KEY)) {
            if (msg.vkcode == '1') {
                aidiff = 1;
                break;
            }
            else if (msg.vkcode == '2') {
                aidiff = 2;
                break;
            }
        }
    }

    while (true) {
        beginDraw();

        drawBoard();
        drawChess();
        drawUI();

        settextcolor(currentcolor == BLACK_CHESS ? BLACK : WHITE);
        setbkmode(TRANSPARENT);
        settextstyle(30, 0, _T("宋体"));

        if (currentcolor == BLACK_CHESS) {
            outtextxy(textX, textY, _T("轮到黑方"));
        }
        else {
            outtextxy(textX, textY, _T("轮到白方"));
        }
        endDraw();

        if (currentcolor == usercollor) {
            while (true) {
                getUserPlace();
                if (isPlaceLegal(boardX, boardY)) {
                    placeChess(boardX, boardY, currentcolor);
                    break;
                }
            }
        }else if (currentcolor == 3 - usercollor) {
            beginDraw();

            drawBoard();
            drawChess();
            drawUI();

            settextcolor(currentcolor == BLACK_CHESS ? BLACK : WHITE);
            setbkmode(TRANSPARENT);
            settextstyle(30, 0, _T("宋体"));
            outtextxy(textX, textY, _T("         AI思考中..."));
            if (currentcolor == BLACK_CHESS) {
                outtextxy(textX, textY, _T("轮到黑方"));
            }
            else {
                outtextxy(textX, textY, _T("轮到白方"));
            }

            endDraw();

            if (aidiff == 1) {
                getAIPlaceDiff_1(currentcolor);
            }
            else if (aidiff == 2) {
                getAIPlaceDiff_2(currentcolor);
            }
            placeChess(boardX, boardY, currentcolor);
        }

        if (checkWin(boardX, boardY, currentcolor)) {
            beginDraw();
            drawBoard();
            drawChess();
            drawUI();
            endDraw();
            break;
        }

        currentcolor = 3 - currentcolor;
        Sleep(10);
    }

    beginDraw();

    drawBoard();
    drawChess();
    drawUI();

    settextcolor(currentcolor == BLACK_CHESS ? BLACK : WHITE);
    setbkmode(TRANSPARENT);
    settextstyle(30, 0, _T("宋体"));

    if (currentcolor == BLACK_CHESS) {
        outtextxy(textX, textY, _T("黑方胜利!   空格键回主菜单"));
    }
    else {
        outtextxy(textX, textY, _T("白方胜利!   空格键回主菜单"));
    }

    endDraw();

    ExMessage msg;
    getmessage(&msg, EX_KEY);
    return;
}

void easterEgg_NKU() {

}

void easterEgg_TJU() {
    beginDraw();

    setbkcolor(RGB(1, 69, 140));
    cleardevice();
    settextcolor(WHITE);
    setbkmode(TRANSPARENT);
    settextstyle(64, 0, _T("宋体"));

    int windowWidth = MARGIN * 2 + (BOARD_SIZE - 1) * GRID_SIZE;
    int windowHeight = MARGIN * 2 + (BOARD_SIZE - 1) * GRID_SIZE + UI_HIGHT;

    int titleWidth = 150;
    int titleHeight = 50;
    int titleX = (windowWidth - titleWidth) / 2 - 215;
    int titleY = windowHeight / 3 - titleHeight;
    outtextxy(titleX, titleY, _T("百卅荣光  强国有我"));

    endDraw();

    Sleep(3000);
}

void easterEgg_SELLENC() {
    beginDraw();

    setbkcolor(WHITE);
    cleardevice();
    settextcolor(BLACK);
    setbkmode(TRANSPARENT);
    settextstyle(30, 0, _T("宋体"));

    int windowWidth = MARGIN * 2 + (BOARD_SIZE - 1) * GRID_SIZE;
    int windowHeight = MARGIN * 2 + (BOARD_SIZE - 1) * GRID_SIZE + UI_HIGHT;

    int titleWidth = 150;
    int titleHeight = 50;
    int titleX = (windowWidth - titleWidth) / 2 - 200;
    int titleY = windowHeight / 3 - titleHeight;
    outtextxy(titleX, titleY, _T("其实这个程序由SellenC一个人完成(>。<)"));

    endDraw();

    Sleep(3000);
}

void menuCircle() {
    initWindow();
    while (true) {
        beginDraw();

        setbkcolor(RGB(210, 180, 140));
        cleardevice();
        settextcolor(BLACK);
        setbkmode(TRANSPARENT);
        settextstyle(64, 0, _T("宋体"));

        int windowWidth = MARGIN * 2 + (BOARD_SIZE - 1) * GRID_SIZE;
        int windowHeight = MARGIN * 2 + (BOARD_SIZE - 1) * GRID_SIZE + UI_HIGHT;

        int titleWidth = 150;
        int titleHeight = 50;
        int titleX = (windowWidth - titleWidth) / 2 - 35;
        int titleY = windowHeight / 3 - titleHeight;
        outtextxy(titleX, titleY, _T("五子棋"));

        settextstyle(24, 0, _T("宋体"));
        int promptWidth = 400;
        int promptHeight = 30;
        int promptX = (windowWidth - promptWidth) / 2;
        int promptY = windowHeight / 2;
        outtextxy(promptX, promptY, _T("    按A键pvp模式，B键pve模式"));

        settextstyle(16, 0, _T("宋体"));
        int authorWidth = 100;
        int authorHeight = 20;
        int authorX = (windowWidth - authorWidth) / 2 - 70;
        int authorY = windowHeight - 30;
        outtextxy(authorX, authorY, _T("作者：南开大学 南天门某组"));

        endDraw();

        ExMessage msg;
        if (peekmessage(&msg, EX_KEY)) {
            if (msg.vkcode == 'A' || msg.vkcode == 'a') {
                pvpMode();
            }
            else if (msg.vkcode == 'B' || msg.vkcode == 'b') {
                pveMode();
            }
            else if (msg.vkcode == 'N' || msg.vkcode == 'n') {
                easterEgg_NKU();
            }
            else if (msg.vkcode == 'T' || msg.vkcode == 't') {
                easterEgg_TJU();
            }
            else if (msg.vkcode == '6') {
                easterEgg_SELLENC();
            }
        }

        Sleep(10);
    }
}

int main() {

    menuCircle();

    return 0;
}

