#include <cstdio>

long long hungarianMaxWeight(int nRows, int nCols, int** weight) {
    if (nRows == 0 || nCols == 0) return 0;

    const long long INF = (long long)4e18;
    int n = nRows, m = nCols;

    long long* potRow   = new long long[n + 1];
    long long* potCol   = new long long[m + 1];
    int*       matchCol = new int[m + 1];
    int*       prevCol  = new int[m + 1];
    long long* minSlack = new long long[m + 1];
    bool*      usedCol  = new bool[m + 1];

    for (int i = 0; i <= n; ++i) potRow[i] = 0;
    for (int j = 0; j <= m; ++j) { potCol[j] = 0; matchCol[j] = 0; prevCol[j] = 0; 
}

    for (int row = 1; row <= n; ++row) {
        matchCol[0] = row;
        int curCol = 0;
        for (int j = 0; j <= m; ++j) { minSlack[j] = INF; usedCol[j] = false; 
}

        do {
            usedCol[curCol] = true;
            int curRow = matchCol[curCol];
            long long delta = INF;
            int nextCol = -1;

            for (int j = 1; j <= m; ++j) {
                if (!usedCol[j]) {
                    long long slack = -(long long)weight[curRow - 1][j - 1]
                                      - potRow[curRow] - potCol[j];
                    if (slack < minSlack[j]) { minSlack[j] = slack; prevCol[j] = curCol; 
}
                    if (minSlack[j] < delta) { delta = minSlack[j]; nextCol = j; 
}
                
}
            
}

            for (int j = 0; j <= m; ++j) {
                if (usedCol[j]) {
                    potRow[matchCol[j]] += delta;
                    potCol[j] -= delta;
                
} else {
                    minSlack[j] -= delta;
                
}
            
}
            curCol = nextCol;
        
} while (matchCol[curCol] != 0);

        do {
            int previous = prevCol[curCol];
            matchCol[curCol] = matchCol[previous];
            curCol = previous;
        
} while (curCol);
    
}

    long long total = 0;
    for (int j = 1; j <= m; ++j) {
        int row = matchCol[j];
        if (row >= 1 && row <= n) total += (long long)weight[row - 1][j - 1];
    
}

    delete[] potRow;
    delete[] potCol;
    delete[] matchCol;
    delete[] prevCol;
    delete[] minSlack;
    delete[] usedCol;
    return total;
}

long long solveInstance() {
    int n, m;
    scanf("%d %d", &n, &m);

    int* edgeU = new int[m];
    int* edgeV = new int[m];
    int* edgeW = new int[m];

    int* adjHead = new int[n + 1];
    int* adjNext = new int[2 * m];
    int* adjTo   = new int[2 * m];
    for (int i = 0; i <= n; ++i) adjHead[i] = -1;

    int edgeCount = 0;
    for (int e = 0; e < m; ++e) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        edgeU[e] = u;
        edgeV[e] = v;
        edgeW[e] = w;

        adjTo[edgeCount] = v;
        adjNext[edgeCount] = adjHead[u];
        adjHead[u] = edgeCount;
        edgeCount++;

        adjTo[edgeCount] = u;
        adjNext[edgeCount] = adjHead[v];
        adjHead[v] = edgeCount;
        edgeCount++;
    
}

    int* color = new int[n + 1];
    for (int i = 0; i <= n; ++i) color[i] = -1;
    int* queue = new int[n + 1];

    for (int start = 1; start <= n; ++start) {
        if (color[start] != -1) continue;
        int qHead = 0, qTail = 0;
        color[start] = 0;
        queue[qTail++] = start;
        while (qHead < qTail) {
            int x = queue[qHead++];
            for (int e = adjHead[x]; e != -1; e = adjNext[e]) {
                int y = adjTo[e];
                if (color[y] == -1) {
                    color[y] = 1 - color[x];
                    queue[qTail++] = y;
                
}
            
}
        
}
    
}

    int countA = 0, countB = 0;
    int* sideIndex = new int[n + 1];
    for (int v = 1; v <= n; ++v) {
        if (color[v] == 0) sideIndex[v] = countA++;
        else               sideIndex[v] = countB++;
    
}

    int rowColor = (countA <= countB) ? 0 : 1;
    int nRows = (rowColor == 0) ? countA : countB;
    int nCols = (rowColor == 0) ? countB : countA;

    long long answer = 0;
    if (nRows > 0 && nCols > 0) {
        int** weight = new int*[nRows];
        for (int i = 0; i < nRows; ++i) {
            weight[i] = new int[nCols];
            for (int j = 0; j < nCols; ++j) weight[i][j] = 0;
        
}

        for (int e = 0; e < m; ++e) {
            int a = edgeU[e], b = edgeV[e], w = edgeW[e];
            int r, c;
            if (color[a] == rowColor) { r = sideIndex[a]; c = sideIndex[b]; 
}
            else                      { r = sideIndex[b]; c = sideIndex[a]; 
}
            if (w > weight[r][c]) weight[r][c] = w;
        
}

        answer = hungarianMaxWeight(nRows, nCols, weight);

        for (int i = 0; i < nRows; ++i) delete[] weight[i];
        delete[] weight;
    
}

    delete[] edgeU;
    delete[] edgeV;
    delete[] edgeW;
    delete[] adjHead;
    delete[] adjNext;
    delete[] adjTo;
    delete[] color;
    delete[] queue;
    delete[] sideIndex;
    return answer;
}

int main() {
    int t;
    scanf("%d", &t);
    for (int i = 0; i < t; ++i) {
        long long result = solveInstance();
        printf("%lld\n", result);
    
}
    return 0;
}