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
DEFINE_RINGQ(flight, struct flight_path, 200);
DEFINE_RINGQ(flight_cmp, struct flight_path, 200);

/*
 * 压缩航点：去掉同一直线上的中间点，只保留转折点和首尾点
 * 结果写回 flight 队列
 */
void flight_path_compress(void)
{

	struct flight_path cur, prev, tmp;
	int8_t dir_x = 0, dir_y = 0;    /* 当前段行进方向 */
	bool first_seg = true;

	flight_cmp_reset();

	if (flight_empty())
		return;

	/* 首点保留 */
	flight_get(&prev);
	// flight_cmp_put(&prev);

	while (!flight_empty()) {
		flight_get(&cur);

		int8_t ndx = 0, ndy = 0;
		if (cur.x != prev.x) 
			ndx = (cur.x > prev.x) ? 1 : -1;
		if (cur.y != prev.y)
			ndy = (cur.y > prev.y) ? 1 : -1;

		if (ndx == 0 && ndy == 0) {
			/* 与上一点重合，直接丢弃 */
			prev = cur;
			continue;
		}

		if (first_seg) 		/* 第一段方向，prev(首点)已保留，无需再放入 */
			first_seg = false;
		else if (ndx != dir_x || ndy != dir_y)  /* 方向变化：prev 是转折点，保留 */
			flight_cmp_put(&prev);
			
		dir_x = ndx;
		dir_y = ndy;
		prev = cur;
	}

	/* 尾点保留 */
	flight_cmp_put(&prev);

	/* 把压缩结果写回原 flight 队列 */
	flight_reset();
	while (!flight_cmp_empty()) {
		flight_cmp_get(&tmp);
		flight_put(&tmp);
	}
}


static inline bool is_nofly_zone_horizontal(void)
{
	uint8_t width = SAME(nofly_zone[0][0], nofly_zone[1][0], nofly_zone[2][0]);
	uint8_t height = SAME(nofly_zone[0][1], nofly_zone[1][1], nofly_zone[2][1]);
	return (width > height);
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
	for (int i = len - 2; i >= 0; i--) {
		struct flight_path tmp = {
			.x = path_buf[i][0],
			.y = path_buf[i][1],
		};
		flight_put(&tmp);
	}
}


/* 处理的是逻辑逻辑起点的bfs算法 */
static bool bfs_shortest_path(uint8_t grid[ROW_MAX][COL_MAX], bool visited[ROW_MAX][COL_MAX], 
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

	struct flight_path cur = {
		.x = start_col_grid,
		.y = start_row_grid,
	};

	queue_put(&cur);
	visited[start_row_grid][start_col_grid] = true;
	parent[start_row_grid][start_col_grid] = -2;

	while (!queue_empty()) {
		queue_get(&cur);
		if (cur.x == exit_col_grid && cur.y == exit_row_grid)
			break;
		for (int i = 0; i < 4; i++) {
			int8_t next_x = cur.x + dir[i][0];
			int8_t next_y = cur.y + dir[i][1];
			if (next_x < 0 || next_x >= COL_MAX || next_y < 0 || next_y >= ROW_MAX)
				continue;
			if (parent[next_y][next_x] == -1 && grid[next_y][next_x] == 1 && visited[next_y][next_x] == false)  {
				parent[next_y][next_x] = cur.y * COL_MAX + cur.x;   // 对这个进行 % COL则获取y 坐标， 进行/ COL 获取x 坐标
				struct flight_path next = {
					.x = next_x,
					.y = next_y,
				};
				queue_put(&next);
				visited[next_y][next_x] = true;
			}
		}
	} 

	bfs_get_route(start_row_grid, start_col_grid, exit_row_grid, exit_col_grid);
	return true;

}	


/* 数组的起点在右上角，我认为的起点在左下角 */

static bool visited_tmp[ROW_MAX][COL_MAX];


void full_coverage_scan(uint8_t grid[ROW_MAX][COL_MAX], bool visited[ROW_MAX][COL_MAX]) {
    bool horizon = is_nofly_zone_horizontal();
    struct flight_path point_path;

    /* 起点不生成对应的航点 */
    visited[ROW_MAX - 1][0] = true;

    if (horizon) {
		for (int i = ROW_MAX - 1; i >= 0; i--) {
		
			bool left_to_right = ((ROW_MAX - 1 - i) % 2 == 0);
			
			int j_start = left_to_right ? 0 : COL_MAX - 1;
			int j_end   = left_to_right ? COL_MAX : -1;
			int j_step  = left_to_right ? 1 : -1;

			for (int j = j_start; j != j_end; j += j_step) {
				
				// 1. 如果是可飞点(1)且未访问，直接加入路径
				if (grid[i][j] == 1 && !visited[i][j]) {
					point_path.x = COL_TO_LOGIC_X(j);
					point_path.y = ROW_TO_LOGIC_Y(i);
					flight_put(&point_path);
					visited[i][j] = true;
					
				} else if (grid[i][j] == 0) {
					bool find = false;
					memset(visited_tmp, 0, sizeof(visited_tmp)); // 重置临时访问表
				
					// 向当前行进方向寻找下一个 1
					for (int k = j + j_step; k != j_end; k += j_step) {
						if (grid[i][k] == 1 && !visited[i][k]) {
							bfs_shortest_path(grid, visited_tmp, 
									ROW_TO_LOGIC_Y(i), COL_TO_LOGIC_X(j - j_step), 
									ROW_TO_LOGIC_Y(i), COL_TO_LOGIC_X(k));
							visited[i][k] = true;
							j = k; // 关键：外层 j 直接跳到 k，避免重复扫描
							find = true;
							break;
						}
					}
					if (!find && (i - 1 >= 0)) { // 防止越界！
						int next_j = left_to_right ? (COL_MAX - 1) : 0;
						bfs_shortest_path(grid, visited_tmp, 
								ROW_TO_LOGIC_Y(i), COL_TO_LOGIC_X(j - j_step), 
								ROW_TO_LOGIC_Y(i - 1), COL_TO_LOGIC_X(next_j));
						visited[i-1][next_j] = true;
					}
				}
			}
		}
	} else {
		for (int j = 0; j < COL_MAX ; j++) {

			bool bottom_to_top = ((COL_MAX - 1 - j) % 2 == 0);
			
			int i_start = bottom_to_top ? ROW_MAX - 1 : 0;
			int i_end   = bottom_to_top ? -1 : ROW_MAX;
			int i_step  = bottom_to_top ? -1 : 1;

			for (int i = i_start; i != i_end; i += i_step) {
				
				// 1. 如果是可飞点(1)且未访问，直接加入路径
				if (grid[i][j] == 1 && !visited[i][j]) {
					point_path.x = COL_TO_LOGIC_X(j);
					point_path.y = ROW_TO_LOGIC_Y(i);
					flight_put(&point_path);
					visited[i][j] = true;
				
				} else if (grid[i][j] == 0) {
					bool find = false;
					memset(visited_tmp, 0, sizeof(visited_tmp)); // 重置临时访问表
					
					// 向当前列行进方向寻找下一个 1
					for (int k = i + i_step; k != i_end; k += i_step) {
						if (grid[k][j] == 1 && !visited[k][j]) {
							bfs_shortest_path(grid, visited_tmp, 
								ROW_TO_LOGIC_Y(i - i_step), COL_TO_LOGIC_X(j), 
								ROW_TO_LOGIC_Y(k), COL_TO_LOGIC_X(j));
							visited[k][j] = true;
							i = k; // 关键：外层 i 直接跳到 k，避免重复扫描
							find = true;
							break;
						}
					}

					if (!find && (j - 1 >= 0)) { // 防止越界！
						int next_i = bottom_to_top ? (ROW_MAX - 1) : 0;
						bfs_shortest_path(grid, visited_tmp, 
							ROW_TO_LOGIC_Y(i - i_step), COL_TO_LOGIC_X(j), 
							ROW_TO_LOGIC_Y(next_i), COL_TO_LOGIC_X(j - 1));
						visited[next_i][j - 1] = true;
					}
				}
			}
		}
	}
	memset(visited_tmp, 0, sizeof(visited_tmp)); // 重置临时访问表
	bfs_shortest_path(grid, visited_tmp, point_path.y, point_path.x, 0, 0);

}



#define TASK_HEIGHT 140

void plan_path(void) 
{
	

	for (int i = 0; i < ROW_MAX; i++)
    		for (int j = 0; j < COL_MAX; j++)
        		grid[i][j] = 1;

    	memset(visited, 0, sizeof(visited));

	grid[6][1] = 0;
	grid[6][2] = 0;
	grid[6][3] = 0;
		
	nofly_zone[0][0] = 6;
	nofly_zone[1][0] = 6;
	nofly_zone[2][0] = 6;
	nofly_zone[0][1] = 1;
	nofly_zone[1][1] = 2;
	nofly_zone[2][1] = 3;


	/* 
		1 1 1 1 1 1 1			
		1 1 1 1 1 1 1
		1 1 1 1 1 1 1
		1 1 1 1 1 1 1
		1 1 1 1 1 1 1
		1 1 1 1 1 1 1
		1 0 0 0 1 1 1
		1 1 1 1 1 1 1
		s 1 1 1 1 1 1
	*/	
	// bfs_shortest_path(grid, visited, 0, 0, 2, 3);


	
	full_coverage_scan(grid, visited);
	flight_path_compress();


#if TEST_POINT 
	uint16_t count = 0;
#endif
	

	while (!flight_empty()) {
		struct flight_path path;
		flight_get(&path);
		if (flight_empty() == true)
			target_point_add(path.x * 50 + 12.5, path.y * 50 + 12.5, TASK_HEIGHT, 0, WP_ACTION_DESCEND_45);
		else 
			target_point_add(path.x * 50 + 12.5, path.y * 50 + 12.5, TASK_HEIGHT, 0, WP_ACTION_PASS);

#if TEST_POINT 
		struct point point;
		target_point_get(&point);
		count++;
		printk_value("count:", count);
		printk_value("row:", path.y);
		printk_value("col:", path.x);
		printk_value("type", point.wp_action);
#endif
		
		
	}
	

}