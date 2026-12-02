#include "crossover.h"

#include <vector>
#include <random>
#include <algorithm>
#include <limits>
#include <omp.h>

namespace{
    struct childAndLength
    {
        std::vector<City> child;
        int length;
    };
}

std::vector<City> crossover::EAX(const std::vector<City>& ParentA, const std::vector<City>& ParentB){
    if(ParentA == ParentB)
        return ParentA;    

    static thread_local std::mt19937 rng(std::random_device{}() + omp_get_thread_num() * 10007);   

    std::vector<City> child;
    std::vector<std::vector<int>> ABcycles;
    std::vector<int> tracedPath;
    int N = ParentA.size();
    std::vector<std::pair<int, int>> adjA(N + 1), adjB(N + 1), intermediate(N + 1);
    bool selectFromA = true;
    int curVertex = (rng() % N) + 1;
    std::vector<std::vector<int>> Eset;
    std::vector<std::vector<int>> subTours;
    std::vector<City> cityByID(N + 1);

    //Lưu lại các đỉnh kề với đỉnh i trong ParentA và ParentB
    adjA[ParentA[0].name].first = ParentA[N - 1].name;
    adjA[ParentA[0].name].second = ParentA[1].name;
    adjA[ParentA[N - 1].name].first = ParentA[N - 2].name;
    adjA[ParentA[N - 1].name].second = ParentA[0].name;

    adjB[ParentB[0].name].first = ParentB[N - 1].name;
    adjB[ParentB[0].name].second = ParentB[1].name;
    adjB[ParentB[N - 1].name].first = ParentB[N - 2].name;
    adjB[ParentB[N - 1].name].second = ParentB[0].name;

    for(int i = 1; i < N - 1; i++){
        adjA[ParentA[i].name].first = ParentA[i - 1].name;
        adjA[ParentA[i].name].second = ParentA[i + 1].name;

        adjB[ParentB[i].name].first = ParentB[i - 1].name;
        adjB[ParentB[i].name].second = ParentB[i + 1].name;
    }

    intermediate = adjA;

    //Tra vị trí của City thông qua tên của nó
    for(int i = 0; i < N; i++)
        cityByID[ParentA[i].name] = ParentA[i];

    // Bước 2: Tạo các ABcycles
    //Tạo AB-Cycles: Bắt đầu tại một đỉnh ngẫu nhiên, tìm chu trình, đi qua cạnh nào thì
    //xóa ngay, nếu được chu trình thì lưu và bắt đầu xét tiếp tại đỉnh đó. Nếu đỉnh đó 
    //mà hết cạnh thì chọn một đỉnh MÀ tại đó vẫn còn cạnh,
    //tức là tại adjA hoặc adjB, first hoặc second vẫn còn giá trị khác -1
    while(true){
        //Kiểm tra xem còn đỉnh nào còn cạnh không
        if(curVertex == -1){
            for(int i = 1; i <= N; i++){
                if(adjA[i].first != -1 || 
                adjA[i].second != -1 || 
                adjB[i].first != - 1 || 
                adjB[i].second != -1){
                    curVertex = i;
                    if(rng() % 2)
                        break;
                }
            }
        }

        //Hết đỉnh
        if(curVertex == -1) 
            break;
        
        //Kiểm tra curVertex có phải đã xuất hiện chưa, nếu rồi thì cắt chu trình
        //Chu trình không bắt buộc phải là chu trình đơn
        // Kiểm tra nếu curVertex ở cuối tracedPath vừa khép thành một chu trình chẵn cạnh
        if (tracedPath.size() >= 3) {
            int pos = -1;

            // Duyệt ngược để tìm vị trí pos gần nhất tạo thành số cạnh chẵn
            for (int i = static_cast<int>(tracedPath.size()) - 2; i >= 0; i--) {
                if (tracedPath[i] == curVertex && (tracedPath.size() - i) % 2 == 1) {
                    pos = i;
                    break;
                }
            }

            if (pos != -1){
                std::vector<int> ABcycle;
                tracedPath.pop_back();

                while (static_cast<int>(tracedPath.size()) > pos + 1) {
                    ABcycle.push_back(tracedPath.back());
                    tracedPath.pop_back();
                }
                ABcycle.push_back(tracedPath.back());

                // Chỉ lưu các chu trình hiệu quả
                if (ABcycle.size() >= 4) {
                    if (!selectFromA) {
                        //đảm bảo cạnh đầu tiên của ABcycle luôn là của ParentA
                        std::rotate(ABcycle.begin(), ABcycle.begin() + 1, ABcycle.end());
                    }
                    ABcycles.push_back(ABcycle);
                }

                // Nếu chu trình vừa cắt khép về tận đỉnh đầu tiên
                if (tracedPath.size() == 1) {
                    tracedPath.pop_back();
                    curVertex = -1;
                    continue;
                }
            }
        }
        
        //Nếu đây là lần đầu chọn
        if(tracedPath.empty()){
            tracedPath.push_back(curVertex);

            //Lấy một đỉnh ngẫu nhiên vẫn nối với đỉnh hiện tại
            while(true){
                int nextVertex = rng() % 4 + 1;

                //push nextVertex vào tracedPath, cạnh nối curVertex và 
                //nextVertex chuyển thành -1, curVertex gán lại bằng nextVertex
                if(nextVertex == 1 && adjA[curVertex].first != -1){
                    selectFromA = false;

                    nextVertex = adjA[curVertex].first;
                    tracedPath.push_back(nextVertex);

                    //Xóa cạnh
                    adjA[curVertex].first = -1;
                    if (adjA[nextVertex].first == curVertex) 
                        adjA[nextVertex].first = -1;
                    else if (adjA[nextVertex].second == curVertex) 
                        adjA[nextVertex].second = -1;
                    
                    curVertex = nextVertex;
                    break;
                }

                if(nextVertex == 2 && adjA[curVertex].second != -1){
                    selectFromA = false;

                    nextVertex = adjA[curVertex].second;
                    tracedPath.push_back(nextVertex);

                    //Xóa cạnh
                    adjA[curVertex].second = -1;
                    if (adjA[nextVertex].first == curVertex) 
                        adjA[nextVertex].first = -1;
                    else if (adjA[nextVertex].second == curVertex) 
                        adjA[nextVertex].second = -1;

                    curVertex = nextVertex;
                    break;
                }

                if(nextVertex == 3 && adjB[curVertex].first != -1){
                    selectFromA = true;

                    nextVertex = adjB[curVertex].first;
                    tracedPath.push_back(nextVertex);

                    //Xóa cạnh
                    adjB[curVertex].first = -1;
                    if (adjB[nextVertex].first == curVertex) 
                        adjB[nextVertex].first = -1;
                    else if (adjB[nextVertex].second == curVertex) 
                        adjB[nextVertex].second = -1;

                    curVertex = nextVertex;
                    break;
                }

                if(nextVertex == 4 && adjB[curVertex].second != -1){
                    selectFromA = true;

                    nextVertex = adjB[curVertex].second;
                    tracedPath.push_back(nextVertex);

                    //Xóa cạnh
                    adjB[curVertex].second = -1;
                    if (adjB[nextVertex].first == curVertex) 
                        adjB[nextVertex].first = -1;
                    else if (adjB[nextVertex].second == curVertex) 
                        adjB[nextVertex].second = -1;
                    
                    curVertex = nextVertex;
                    break;
                }
            }

            continue;
        }

        //Nếu cần chọn từ A
        if(selectFromA){
            
            if(adjA[curVertex].first != -1 && adjA[curVertex].second != -1){
                int choice = rng() % 2;

                if(choice){
                    int nextVertex = adjA[curVertex].first;

                    adjA[curVertex].first = -1;
                    if (adjA[nextVertex].first == curVertex) 
                        adjA[nextVertex].first = -1;
                    else if (adjA[nextVertex].second == curVertex) 
                        adjA[nextVertex].second = -1;

                    curVertex = nextVertex;
                    tracedPath.push_back(curVertex);
                }

                else{
                    int nextVertex = adjA[curVertex].second;

                    adjA[curVertex].second = -1;
                    if (adjA[nextVertex].first == curVertex) 
                        adjA[nextVertex].first = -1;
                    else if (adjA[nextVertex].second == curVertex) 
                        adjA[nextVertex].second = -1;
                    
                    curVertex = nextVertex;
                    tracedPath.push_back(curVertex);
                }
            }

            else if(adjA[curVertex].first != -1){
                int nextVertex = adjA[curVertex].first;

                adjA[curVertex].first = -1;
                if (adjA[nextVertex].first == curVertex) 
                    adjA[nextVertex].first = -1;
                else if (adjA[nextVertex].second == curVertex) 
                    adjA[nextVertex].second = -1;
                
                curVertex = nextVertex;
                tracedPath.push_back(curVertex);
            }

            else if(adjA[curVertex].second != -1){
                int nextVertex = adjA[curVertex].second;

                adjA[curVertex].second = -1;
                if (adjA[nextVertex].first == curVertex) 
                    adjA[nextVertex].first = -1;
                else if (adjA[nextVertex].second == curVertex) 
                    adjA[nextVertex].second = -1;

                curVertex = nextVertex;
                tracedPath.push_back(curVertex);
            }

            else{
                tracedPath.clear();
                curVertex = -1;
            }

            selectFromA = false;
            continue;
        }

        //Nếu chọn từ B
        if(adjB[curVertex].first != -1 && adjB[curVertex].second != -1){
            int choice = rng() % 2;

            if(choice){
                int nextVertex = adjB[curVertex].first;

                adjB[curVertex].first = -1;
                if (adjB[nextVertex].first == curVertex) 
                    adjB[nextVertex].first = -1;
                else if (adjB[nextVertex].second == curVertex) 
                    adjB[nextVertex].second = -1;

                curVertex = nextVertex;
                tracedPath.push_back(curVertex);
            }

            else{
                int nextVertex = adjB[curVertex].second;

                adjB[curVertex].second = -1;
                if (adjB[nextVertex].first == curVertex) 
                    adjB[nextVertex].first = -1;
                else if (adjB[nextVertex].second == curVertex) 
                    adjB[nextVertex].second = -1;
                
                curVertex = nextVertex;
                tracedPath.push_back(curVertex);
            }
        }

        else if(adjB[curVertex].first != -1){
            int nextVertex = adjB[curVertex].first;

            adjB[curVertex].first = -1;
            if (adjB[nextVertex].first == curVertex) 
                adjB[nextVertex].first = -1;
            else if (adjB[nextVertex].second == curVertex) 
                adjB[nextVertex].second = -1;
            
            curVertex = nextVertex;
            tracedPath.push_back(curVertex);
        }

        else if(adjB[curVertex].second != -1){
            int nextVertex = adjB[curVertex].second;

            adjB[curVertex].second = -1;
            if (adjB[nextVertex].first == curVertex) 
                adjB[nextVertex].first = -1;
            else if (adjB[nextVertex].second == curVertex) 
                adjB[nextVertex].second = -1;

            curVertex = nextVertex;
            tracedPath.push_back(curVertex);
        }

        else{
            tracedPath.clear();
            curVertex = -1;
        }

        selectFromA = true;
    }

    //Bước 3: Tạo ra E set, sử dụng random strategy, 50/50 chọn một ABcycle trong tập ABcycles
    if(ABcycles.empty())
        return ParentA;
    
    for (unsigned int i = 0; i < ABcycles.size(); i++){
        if (rng() % 2 == 1)
            Eset.push_back(ABcycles[i]);
    } 

    //Nếu trật hết
    if (Eset.empty())
        Eset.push_back(ABcycles[rng() % ABcycles.size()]);

    //Bước 4: Từ các ABcycle trong E set, tạo một trung gian từ ParentA bằng cách sau: 
    // Với mỗi ABcycle, loại bỏ khỏi ParentA các cạnh từ ParentA trong ABcycle, thêm vào các cạnh 
    // từ ParentB trong ABcycle.

    //Xóa toàn bộ các cạnh từ ParentA trong E set
    for (unsigned int i = 0; i < Eset.size(); i++){
        int M = static_cast<int>(Eset[i].size());
        for (int j = 0; j < M; j += 2) {
            int u = Eset[i][j];
            int v = Eset[i][j + 1];

            // Xóa chiều u - v
            if (intermediate[u].first == v) 
                intermediate[u].first = -1;
            
            else if (intermediate[u].second == v) 
                intermediate[u].second = -1;

            // Xóa chiều v - u
            if (intermediate[v].first == u) 
                intermediate[v].first = -1;
            
            else if (intermediate[v].second == u) 
                intermediate[v].second = -1;
        }
    }

    //Thêm các cạnh từ ParentB trong E set
    for (unsigned int i = 0; i < Eset.size(); i++) {
        int M = static_cast<int>(Eset[i].size());
        for (int j = 1; j < M; j += 2) {
            int u = Eset[i][j];
            int v = Eset[i][(j + 1) % M];

            // Thêm chiều u - v vào ô đang là -1
            if (intermediate[u].first == -1) 
                intermediate[u].first = v;
            
            else 
                intermediate[u].second = v;

            // Thêm chiều v - u vào ô đang là -1
            if (intermediate[v].first == -1) 
                intermediate[v].first = u;
        
            else intermediate[v].second = u;
        }
    }

    // Bước 5: Từ tập cạnh intermediate này, tạo một con mới.
    
    while(true){
        //Tìm tất cả các subtour trong intermediate
        subTours.clear();
        std::vector<int> subTourID(N + 1, -1);

        for(unsigned int i = 1; i <= N; i++){
            if(subTourID[i] == -1){
                std::vector<int> subTour;
                int ID = subTours.size();
                int startVertex = i;
                int preVertex = startVertex;
                int nextVertex = intermediate[startVertex].first;
                
                subTour.push_back(startVertex);
                subTourID[startVertex] = ID;

                while(nextVertex != startVertex){
                    subTourID[nextVertex] = ID;
                    subTour.push_back(nextVertex);
                    int stepNext = (intermediate[nextVertex].first != preVertex) ? 
                                    intermediate[nextVertex].first : intermediate[nextVertex].second;
                    preVertex = nextVertex;
                    nextVertex = stepNext;
                }

                subTours.push_back(subTour);
            }
        }

        //Nếu số subTour là 1 thì kết thúc vòng lặp
        int m = subTours.size();

        if(m <= 1)
            break;

        //Tìm subtour có kích cỡ nhỏ nhất
        int r = 0;
        int minDelta = std::numeric_limits<int>::max();
        int bestU1 = -1; int bestU2 = -1; // Cạnh e
        int bestV1 = -1; int bestV2 = -1; // Cạnh e'

        for(unsigned int i = 1; i < m; i++)
            if(subTours[i].size() < subTours[r].size())
                r = i;

        //Tìm tập các cạnh e sao cho d(e) + d(e') - d(e'') - d(e''') đạt max
        // e thuộc subtour r, e' thuộc những subtour còn lại, e'' và e''' là hai cạnh nối 
        // hai đầu lại với nhau sau khi loại bỏ
        for(int i = 0; i < subTours[r].size(); i++){
            //Hai đỉnh của cạnh
            int U1 = subTours[r][i];
            int U2 = -1;
            //Độ dài của cạnh
            int lengthU = -1;
            int lengthV = -1;

            if(i < subTours[r].size() - 1)
                U2 = subTours[r][i + 1];
            else
                U2 = subTours[r][0];

            lengthU = tspproblem::distanceFunc(cityByID[U1], cityByID[U2]);

            //Duyệt các cạnh không thuộc subtour r, hay e'
            for(int j = 1; j <= N; j++){ //Đoạn này đang thay j++ bằng j = j + 10
                if(subTourID[j] != r){
                    int V1 = j;
                    for (int V2 : {intermediate[j].first, intermediate[j].second}){
                        int minGamma = 0;
                        //Nối thử các đầu với nhau
                        int gamma1 = tspproblem::distanceFunc(cityByID[U1], cityByID[V1]) + tspproblem::distanceFunc(cityByID[U2], cityByID[V2]);
                        int gamma2 = tspproblem::distanceFunc(cityByID[U1], cityByID[V2]) + tspproblem::distanceFunc(cityByID[U2], cityByID[V1]);

                        lengthV = tspproblem::distanceFunc(cityByID[V1], cityByID[V2]);

                        if(gamma1 < gamma2){
                            minGamma = minGamma + gamma1 - lengthU - lengthV;

                            //Nếu minGamma là cái tốt nhất hiện tại thì lưu lại
                            if(minGamma < minDelta){
                                minDelta = minGamma;
                                bestU1 = U1;
                                bestU2 = U2;
                                bestV1 = V1;
                                bestV2 = V2;
                            }
                        }

                        else{
                            minGamma = minGamma + gamma2 - lengthU - lengthV;

                            //Nếu minGamma là cái tốt nhất hiện tại thì lưu lại
                            if(minGamma < minDelta){
                                minDelta = minGamma;
                                bestU1 = U1;
                                bestU2 = U2;
                                bestV1 = V2;
                                bestV2 = V1;
                            }
                        }
                    }                 
                }
            }

            // Nếu vòng lên không tìm được cạnh thay
            
        }

        //Thực hiện xóa và nối cạnh
        // Xóa cạnh U và V
        if(intermediate[bestU1].first == bestU2)
            intermediate[bestU1].first = -1;

        else
            intermediate[bestU1].second = -1;
        
        if(intermediate[bestU2].first == bestU1)
            intermediate[bestU2].first = -1;

        else
            intermediate[bestU2].second = -1;

        if(intermediate[bestV1].first == bestV2)
            intermediate[bestV1].first = -1;

        else
            intermediate[bestV1].second = -1;
        
        if(intermediate[bestV2].first == bestV1)
            intermediate[bestV2].first = -1;

        else
            intermediate[bestV2].second = -1;

        // Nối U1 với V1, U2 với V2
        if(intermediate[bestU1].first == -1)
            intermediate[bestU1].first = bestV1;

        else
            intermediate[bestU1].second = bestV1;

        if(intermediate[bestU2].first == -1)
            intermediate[bestU2].first = bestV2;

        else
            intermediate[bestU2].second = bestV2;

        if(intermediate[bestV1].first == -1)
            intermediate[bestV1].first = bestU1;

        else
            intermediate[bestV1].second = bestU1;

        if(intermediate[bestV2].first == -1)
            intermediate[bestV2].first = bestU2;

        else
            intermediate[bestV2].second = bestU2;
    }

    // Tạo child
    for (int id : subTours[0]) {
        child.push_back(cityByID[id]);
    }
    return child;
}

//breadth crossover: Lai hai bố mẹ nhiều lần với nhau
std::vector<std::vector<City>> crossover::breadthCrossover(const std::vector<City>& ParentA, const std::vector<City>& ParentB){
    std::vector<std::vector<City>> childs;
    std::vector<childAndLength> combined(16);

    for(int i = 0; i < 16; i++){ 
        std::vector<City> child;
        child = EAX(ParentA, ParentB);
        int len = tspproblem::distanceTotal(child);

        combined[i] = {std::move(child), len};
    }
    
   std::partial_sort(combined.begin(), combined.begin() + 2, combined.end(), [](const childAndLength& a, const childAndLength& b){
        return a.length < b.length;
    });

    childs.reserve(2);
    childs.push_back(combined[0].child);
    childs.push_back(combined[1].child);
    
    return childs;
}

//Lấy hai child tốt nhất tiếp tục lai với nhau
std::vector<std::vector<City>> crossover::deepCrossover(const std::vector<City>& ParentA, const std::vector<City>& ParentB){
    static thread_local std::mt19937 rng(std::random_device{}() + omp_get_thread_num() * 10007);

    std::vector<std::vector<City>> childs = breadthCrossover(ParentA, ParentB);

    if (rng() % 5 == 2 || childs[0] == childs[1]){
        return childs;
    }
    
    return deepCrossover(childs[0], childs[1]);
}