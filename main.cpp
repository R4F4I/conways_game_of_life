#include <iostream>
#include <vector>

using namespace std;



#define BG_GREY   "\033[40m"
#define BG_GREEN "\033[42m"
#define RESET    "\033[0m"


class cell
{
public:
    int N,status;

    cell(){
        N=0;
        status=0;
    }
    void SetCell(int status){
        N=0;
        this->status=status;
    }

    // 1. LIVE CELL(N)<2 OR CELL(N)>3 = DEAD CELL       CELL(N), neighours of CELL
    // 2. LIVE CELL(N)=2 OR CELL(N)=3 = LIVE CELL
    // 3. DEAD CELL(N)=3 = LIVE CELL
    void setStatus(){
        if (status==1){
            if (N<2 || N>3){
                status=0;
            }
            // no need to explicitly apply rule 2
        }else{
            if (N==3)
                status=1;
        }
    }
};

class grid{

public:
    vector<vector<cell>> cell;
    int height, width;

    grid(int h, int w)   :   height(h),width(w)
    {
        
        cell.resize(height);
        for (size_t i = 0; i < h; i++)
        {
            cell[i].resize(width);
            for (size_t j = 0; j < w; j++)
            {
                cell[i][j].SetCell(0);
            }
        }
    }

    // set blinker pattern with i and j being the middle of the shape
    void setBlinkerPattern(int i, int j){
        cell[i][j].SetCell(1);
        cell[i-1][j].SetCell(1);
        cell[i+1][j].SetCell(1);
    }

    // A helper to safely set a cell's status after checking bounds
    void safeSetCell(int r, int c, int status) {
        if (isValid(r, c)) {
            cell[r][c].SetCell(status);
        }
    }

    // --- NEW FUNCTION: setPulsarPattern ---

    /**
     * @brief Places a Pulsar pattern centered at the given coordinates.
     * The Pulsar is a period-3 oscillator that fits in a 13x13 box.
     * This function handles boundary checks, so any parts of the
     * pattern that would be off-grid are simply not drawn.
     * @param center_r The row for the center of the pattern.
     * @param center_c The column for the center of the pattern.
     */
    void setPulsarPattern(int center_r, int center_c) {
        // Define the relative coordinates for one quadrant of the pulsar.
        // We only need to define these few points, and symmetry will do the rest.
        std::vector<std::pair<int, int>> quadrant_offsets = {
            {0, 2}, {0, 3}, {0, 4}, // The inner horizontal blocks
            {0, 8}, {0, 9}, {0, 10},// The outer horizontal blocks
            
            {2, 0}, {3, 0}, {4, 0}, // The inner vertical blocks
            {2, 5}, {3, 5}, {4, 5}, // The outer vertical blocks

            {5, 2}, {5, 3}, {5, 4}, // The middle horizontal blocks
            {5, 8}, {5, 9}, {5, 10} // The middle horizontal blocks
        };
        // Define the relative coordinates for one quadrant of the pulsar's main frame.
        std::vector<std::pair<int, int>> frame_offsets = {
            {1, 6}, {2, 6}, {3, 6}, {4, 6},
            {6, 1}, {6, 2}, {6, 3}, {6, 4}
        };


        for(const auto& offset : frame_offsets){
            int dr = offset.first;  // Delta row
            int dc = offset.second; // Delta col

            // Use symmetry to place the point in all 4 quadrants
            safeSetCell(center_r + dr, center_c + dc, 1); // Top-right
            safeSetCell(center_r - dr, center_c + dc, 1); // Bottom-right
            safeSetCell(center_r + dr, center_c - dc, 1); // Top-left
            safeSetCell(center_r - dr, center_c - dc, 1); // Bottom-left
        }
    }

    void setGliderPattern(int i,int j){
        safeSetCell(i-1,j,1);
        safeSetCell(i-2,j-1,1);
        safeSetCell(i,j,1);
        safeSetCell(i,j-1,1);
        safeSetCell(i,j-2,1);
    }


    // A helper function to check if coordinates are valid
    bool isValid(int r, int c) {
        return r >= 0 && r < height && c >= 0 && c < width;
    }

    // check valid neighbourhood, a 3 x 3 where x,y are the center
    int getN(int row, int col) {
        int active_count = 0;
        
        // Loop through the 3x3 area centered at (row, col)
        for (int dr = -1; dr <= 1; ++dr) { // dr = delta row
            for (int dc = -1; dc <= 1; ++dc) { // dc = delta col
                
                // Skip the center cell itself
                if (dr == 0 && dc == 0) {
                    continue;
                }

                int neighbor_row = row + dr;
                int neighbor_col = col + dc;

                // *** THE MOST IMPORTANT PART: BOUNDARY CHECK ***
                if (isValid(neighbor_row, neighbor_col)) {
                    // If the neighbor is valid, check its status
                    if (cell[neighbor_row][neighbor_col].status == 1) {
                        active_count++;
                    }
                }
            }
        }
        return active_count;
    }
    void updateGridStatus() {
        for (int r = 0; r < height; ++r) {
            for (int c = 0; c < width; ++c) {
                cell[r][c].N = getN(r, c);
            }
        }
    }


    void step(){
        // cout<<"starting step\n";
        updateGridStatus();
        for (size_t i = 0; i < height; i++){
            for (size_t j = 0; j < width; j++){
                // update neighbours
                cell[i][j].setStatus();
            }
        }
    }

    void print() {
        // for (const auto& row : cell) {
        //     for (auto& cell : row) {
        //         if (cell =='.')
        //         {
        //             cout << BG_GREEN << "  "<<RESET;
        //         } else if (cell=='#')
        //         {
        //             cout << BG_GREY << "  "<<RESET;
                
        //         }
        //         else{
        //             cout << cell << " ";
    
        //         }
                
        //     }
        //     cout << endl;
        // }

        
        for (size_t i = 0; i < height; i++){
            for (size_t j = 0; j < width; j++){
                if (cell[i][j].status==1){
                    cout<<BG_GREEN<<" "<<RESET;
                    
                } else {
                    // cout<<BG_GREY<<" "<<RESET;
                    cout<<" ";
                }
            }
            cout<<endl;
        }

        // Moves the cursor back up to the top of the maze to create an animation effect
        // Note: This might not work on all terminals (e.g., Windows cmd prompt).
        // A simpler alternative is system("cls") on Windows or system("clear") on Linux/macOS.
        cout << "\033[" << this->height << "A";
        cout << "\033[" << this->width * 2 << "D";
        // this_thread::sleep_for(chrono::milliseconds(50)); // Pause to make it watchable
    }
};


// perform 1 step of the sim
// ? RULES:
// 1. LIVE CELL(N)<2 OR CELL(N)>3 = DEAD CELL       CELL(N), neighours of CELL
// 1. LIVE CELL(N)=2 OR CELL(N)=3 = DEAD CELL
// 1. DEAD CELL(N)=3 = LIVE CELL



int main(){

    std::cout << "\033[?25l" << std::endl;// hide cursor
    // cout<<"defining grid"<<endl;
    grid g(50,80);

    g.setBlinkerPattern(20,20);
    g.setGliderPattern(10,10);


    // cout<<"defined grid"<<endl;
    system("cls");
    while (true)
    {
        g.step();
        // cout<<"performed step"<<endl;
        g.print();
        // cout<<" printed"<<endl;
    }
    


}