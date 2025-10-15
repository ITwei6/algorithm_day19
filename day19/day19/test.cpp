class Solution {
public:
    typedef pair<int, int>PII;
    int dx[4] = { 0,0,1,-1 };
    int dy[4] = { 1,-1,0,0 };
    void Flodfill(vector<vector<char>>& grid, int sr, int sc, vector<vector<bool>>& vis)
    {
        queue<PII>q;
        int m = grid.size(), n = grid[0].size();
        //先将要开始遍历的位置入队列
        q.push({ sr,sc });
        //当入队列就说明已经遍历过这个陆地了，就要设置为true
        vis[sr][sc] = true;
        while (!q.empty())
        {
            //将扩展位置获取出来，将对应的vis位置设置为true，表示已经扩展
            auto [a, b] = q.front();
            q.pop();
            //然后再向四个方向进行扩展，只有是陆地才会扩展，不是1就不入队列，要已经已经扩展过的位置就不要再扩展了
            for (int i = 0; i < 4; i++)
            {
                int x = a + dx[i], y = b + dy[i];
                if (x >= 0 && x < m && y >= 0 && y < n && grid[x][y] == '1' && vis[x][y] == false)
                {
                    q.push({ x,y });
                    vis[x][y] = true;//已经扩展
                }
            }
        }
    }
    int numIslands(vector<vector<char>>& grid)
    {
        int m = grid.size(), n = grid[0].size(), ret = 0;
        vector<vector<bool>>vis(m);
        for (int i = 0; i < m; i++)vis[i].resize(n);
        for (int i = 0; i < m; i++)
        {
            for (int j = 0; j < n; j++)
            {
                vis[i][j] = false;
                cout << vis[i][j];
            }
        }
        for (int i = 0; i < m; i++)
        {

            for (int j = 0; j < n; j++)
            {
                //cout<<endl;
                //cout<<vis[i][j];
                if (grid[i][j] == '1' && vis[i][j] == false)
                {
                    ret++;
                    Flodfill(grid, i, j, vis);
                    //使用一次floodfill算法就能找到一个岛屿
                    //cout<<ret<<endl;
                }
            }
        }
        return ret;

    }
};
class Solution {
public:
    typedef pair<int, int> PII;
    int dx[4] = { 0,0,1,-1 };
    int dy[4] = { 1,-1,0,0 };
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color)
    {
        int prev = image[sr][sc];//先保存一份初始位置上的颜色
        if (prev == color)return image;
        int m = image.size();
        int n = image[0].size();
        //需要队列来辅助,队列中存储的是坐标
        queue<PII> q;
        //先将第一层入队列
        q.push({ sr,sc });
        while (!q.empty())
        {
            //将位置获取出来进行修改颜色
            auto [a, b] = q.front();
            q.pop();
            image[a][b] = color;
            //队头弹出后要从四方扩展,要入该位置的四个位置
            for (int i = 0; i < 4; i++)
            {
                //将四个位置枚举出来，放入队列中，但要注意不能越界
                int x = a + dx[i], y = b + dy[i];
                if (x >= 0 && x < m && y >= 0 && y < n && image[x][y] == prev)
                    q.push({ x,y });
            }
        }
        return image;
    }
};