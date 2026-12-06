#include "path_planner.h"
#include "point.h"
#include "ano.h"
#include "ringq.h"


static const int8_t dir[4][2] = {
    { 0,  1},  // 右
    { 1,  0},  // 下
    { 0, -1},  // 左
    {-1,  0}   // 上
};
/* 实际上是7x9的格子 */
#define ROW_MAX 9 
#define COL_MAX 7

// 逻辑坐标: x ∈ [0, COL_MAX-1], y ∈ [0, ROW_MAX-1]，原点在左下角
// 数组索引: row ∈ [0, ROW_MAX-1], col ∈ [0, COL_MAX-1]，[0][0] 在左上角
#define LOGIC_TO_ROW(y)   ((ROW_MAX - 1) - (y))
#define LOGIC_TO_COL(x)   (x)
#define ROW_TO_LOGIC_Y(row) ((ROW_MAX - 1) - (row))
#define COL_TO_LOGIC_X(col) (col)


static uint8_t grid[ROW_MAX][COL_MAX];
static bool visited[ROW_MAX][COL_MAX];
static uint8_t nofly_zone[3][2]; /*  [y x]  */
static uint8_t path_buf[ROW_MAX * COL_MAX][2]; 



DEFINE_RINGQ(queue, struct flight_path, 32);


static inline bool is_nofly_zone_horizontal(void)
{

	uint8_t col_min = nofly_zone[0][1];
	uint8_t col_max = nofly_zone[0][1];
	uint8_t row_min = nofly_zone[0][0];
	uint8_t row_max = nofly_zone[0][0];

	for (int i = 1; i < 3; i++) { // 从1开始，0已用于初始化
		if (nofly_zone[i][1] > col_max) 
			col_max = nofly_zone[i][1];
		if (nofly_zone[i][1] < col_min) 
			col_min = nofly_zone[i][1];
		if (nofly_zone[i][0] > row_max) 
			row_max = nofly_zone[i][0];
		if (nofly_zone[i][0] < row_min) 
			row_min = nofly_zone[i][0];
	}

	uint8_t width  = col_max - col_min + 1;
	uint8_t height = row_max - row_min + 1; 

	return width >= height;
}


void bfs(const uint8_t grid[ROW_MAX][COL_MAX], bool visited[ROW_MAX][COL_MAX], uint8_t x, uint8_t y)
{
	
	flight_path_point_add(x, y);
	visited[x][y] = true;
	while(!flight_path_point_empty()) {
		struct flight_path cur_point;
		flight_path_point_get(&cur_point);

		for (int i = 0; i < 4; i++) {
			int next_x = cur_point.x + dir[i][0];
			int next_y = cur_point.y + dir[i][1];
			if (next_x < 0 || next_x >= ROW_MAX || next_y < 0 || next_y >= COL_MAX) 
				continue;
			
			if(!visited[next_x][next_y] && grid[next_x][next_y] == 1) {
				flight_path_point_add(next_x, next_y);
				visited[next_x][next_y] = true;
			}
		}
		
	}
}

/* 0 : 是正常航点 1：是禁飞区 */





void path_planner_set_nofly_zone(uint8_t x1, uint8_t y1,
				uint8_t x2, uint8_t y2,
				uint8_t x3, uint8_t y3 )
{
	grid[y1][x1] = 0;
	grid[y2][x2] = 0;
	grid[y3][x3] = 0;

	nofly_zone[0][0] = x1;
	nofly_zone[1][0] = x2;
	nofly_zone[2][0] = x3;
	nofly_zone[0][1] = y1;
	nofly_zone[1][1] = y2;
	nofly_zone[2][1] = y3;
}

static int8_t parent[ROW_MAX][COL_MAX];


static void bfs_get_route(uint8_t start_row_grid, uint8_t start_col_grid, 
			uint8_t exit_row_grid, uint8_t exit_col_grid)
{
	int len = 0;
	int row = exit_row_grid;
	int col = exit_col_grid;

	
	
	while ((parent[row][col] != -2)) {
		path_buf[len][0] = COL_TO_LOGIC_X(col);
		path_buf[len][1] = ROW_TO_LOGIC_Y(row);
		len++;
		int p = parent[row][col];
		col = p % COL_MAX;	/* 列 x */
		row = p / COL_MAX;      /*  行 y */
	}
	// 加入起点
	path_buf[len][0] = COL_TO_LOGIC_X(start_col_grid);
	path_buf[len][1] = ROW_TO_LOGIC_Y(start_row_grid);
	len++;

	// 正序写入飞行路径队列  /* 改这里就可以进行是否需要start点 */
	for (int i = len - 2; i >= 0; i--)
		flight_path_point_add(path_buf[i][0], path_buf[i][1]);  // (x,y) 逻辑坐标
}



static bool bfs_shortest_path(const uint8_t grid[ROW_MAX][COL_MAX], bool visited[ROW_MAX][COL_MAX], 
				uint8_t start_row, uint8_t start_col, 
				uint8_t exit_row, uint8_t exit_col)
{
	for (int row = 0; row < ROW_MAX; row++) 
		for (int col = 0; col < COL_MAX; col++)
			parent[row][col] = -1;

	uint8_t start_row_grid = LOGIC_TO_ROW(start_row);
	uint8_t start_col_grid = LOGIC_TO_COL(start_col);
	uint8_t exit_row_grid = LOGIC_TO_ROW(exit_row);
	uint8_t exit_col_grid = LOGIC_TO_COL(exit_col);
			
	/* start 和 exit 都不可通行 */
	if (grid[start_row_grid][start_col_grid] != 1 || grid[exit_row_grid][exit_col_grid] != 1)
		return false;

	/* 广度优先算法 这里需要对原始grid列进行探索 */
	queue_reset();

	struct flight_path path_grid = {
		.x = start_col_grid,
		.y = start_row_grid,
	};

	queue_put(&path_grid);
	// flight_path_point_add(start_col_grid, start_row_grid); /* 列是x，行是y */
	visited[start_row_grid][start_col_grid] = true;

	parent[start_row_grid][start_col_grid] = -2;
	bool found = false;

	while (!flight_path_point_empty()) {
		struct flight_path cur;
		flight_path_point_get(&cur);

		if (cur.x == exit_col_grid && cur.y == exit_row_grid) {
			found = true;
			break;
		}

		for (int i = 0; i < 4; i++) {
			int8_t next_x = cur.x + dir[i][0];
			int8_t next_y = cur.y + dir[i][1];

			if (next_x < 0 || next_x >= COL_MAX || next_y < 0 || next_y >= ROW_MAX)
				continue;
			if (parent[next_y][next_x] == -1 && grid[next_y][next_x] == 1 && visited[next_y][next_x] == false)  {
				parent[next_y][next_x] = cur.y * COL_MAX + cur.x;   // 对这个进行 % COL则获取y 坐标， 进行/ COL 获取x 坐标
				flight_path_point_add(next_x, next_y);
				visited[next_y][next_x] = true;
			}
			
			
		}
	}

	if (!found) 
		return false;
	
	
	flight_path_point_reset();
	bfs_get_route(start_row_grid, start_col_grid, exit_row_grid, exit_col_grid);

	return true;

}	


/* 数组的起点在右上角，我认为的起点在左下角 */

void test_bfc(void) 
{
	

	for (int i = 0; i < ROW_MAX; i++)
    		for (int j = 0; j < COL_MAX; j++)
        		grid[i][j] = 1;

    	memset(visited, 0, sizeof(visited));

	grid[7][1] = 0;
	grid[7][2] = 0;
	grid[7][3] = 0;
		

	/* 
		1 1 1 1 1 1 1
		1 1 1 1 1 1 1
		1 1 1 1 1 1 1
		1 1 1 1 1 1 1
		1 1 1 1 1 1 1
		1 1 1 1 1 1 1
		1 1 1 e 1 1 1
		1 0 0 0 1 1 1
		s 1 1 1 1 1 1
	*/
	
	bfs_shortest_path(grid, visited, 0, 0, 2, 3);

	uint16_t count = 0;
	
	while (!flight_path_point_empty()) {
		struct flight_path path;
		flight_path_point_get(&path);

		count++;
		ano_printf(g_com_ano, "count:", count);
		ano_printf(g_com_ano, "row:", path.y);
		ano_printf(g_com_ano, "col:", path.x);
		
	}
	

}







