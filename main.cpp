#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m,n;
    if(!(cin>>m>>n)) return 0;
    vector<vector<int>> a(m, vector<int>(n));
    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            cin>>a[i][j];
        }
    }
    int H = 3*m, W = 3*n;
    vector<vector<int>> center(H, vector<int>(W, -1));
    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            center[3*i+1][3*j+1] = a[i][j];
        }
    }

    auto is_center = [&](int r,int c){
        return r>=0 && r<H && c>=0 && c<W && center[r][c] != -1;
    };

    // Predefine neighbor offsets
    const int d1[4][2] = {{-1,0},{1,0},{0,-1},{0,1}};
    const int d2[8][2] = {{-2,0},{2,0},{0,-2},{0,2},{-1,-1},{-1,1},{1,-1},{1,1}};

    for(int r=0;r<H;r++){
        for(int c=0;c<W;c++){
            int outv;
            if(center[r][c] != -1){
                outv = center[r][c];
            } else {
                long long sumA=0, cntA=0;
                long long sumB=0, cntB=0;
                for(auto &d: d1){
                    int rr = r + d[0], cc = c + d[1];
                    if(is_center(rr,cc)){
                        sumA += center[rr][cc];
                        cntA++;
                    }
                }
                for(auto &d: d2){
                    int rr = r + d[0], cc = c + d[1];
                    if(is_center(rr,cc)){
                        sumB += center[rr][cc];
                        cntB++;
                    }
                }
                if(cntA==0 && cntB>0){
                    outv = int(floor((long double)sumB / (long double)cntB + 1e-12L));
                } else if(cntB==0 && cntA>0){
                    outv = int(floor((long double)sumA / (long double)cntA + 1e-12L));
                } else {
                    long double meanA = cntA? (long double)sumA / (long double)cntA : 0.0L;
                    long double meanB = cntB? (long double)sumB / (long double)cntB : 0.0L;
                    long double val = meanA * 0.8L + meanB * 0.2L;
                    outv = (int)floor(val + 1e-12L);
                }
                if(outv < 0) outv = 0;
                if(outv > 100) outv = 100;
            }
            cout << outv;
            if(c+1<W) cout << ' ';
            else cout << ' ';
        }
        cout << '\n';
    }
    return 0;
}
