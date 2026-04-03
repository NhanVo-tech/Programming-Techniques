#include "dragon.h"

// ***
// If you don't want to lose a LOT of points, please don't add any libraries here. T_T
// ***

////////////////////////////////////////////////////////////////////////
/// STUDENT'S ANSWER BEGINS HERE
/// Complete the following functions
/// DO NOT modify any parameters in the functions.
////////////////////////////////////////////////////////////////////////

Dragon dragons[MAX_DRAGONS];
int dragonDamages[5];
int N;

// Helper function to trim whitespace
string trim(const string& str) {
    size_t first = 0;
    size_t last = str.length() - 1;
    while (first < str.length() && (str[first] == ' ' || str[first] == '\t' || str[first] == '\n' || str[first] == '\r')) {
        ++first;
    }
    while (last > first && (str[last] == ' ' || str[last] == '\t' || str[last] == '\n' || str[last] == '\r')) {
        --last;
    }
    if (first > last) return "";
    return str.substr(first, last - first + 1);
}

// Helper function to parse a JSON-like array
void parseStringArray(const string& line, string result[], int& size) {
    size = 0;
    if (line.empty() || line[0] != '[' || line[line.length() - 1] != ']') return;
    
    string content = line.substr(1, line.length() - 2);
    stringstream ss(content);
    string item;
    
    while (getline(ss, item, ',')) {
        item = trim(item);
        if (item.length() >= 2 && item[0] == '"' && item[item.length() - 1] == '"') {
            item = item.substr(1, item.length() - 2);
        }
        if (size < MAX_DRAGONS) {
            result[size++] = item;
        }
    }
}

// Helper function to parse integer array (with semicolon separators)
void parseIntArray(const string& line, int result[], int& size, int maxSize) {
    size = 0;
    if (line.empty() || line[0] != '[' || line[line.length() - 1] != ']') return;
    
    string content = line.substr(1, line.length() - 2);
    stringstream ss(content);
    string item;
    
    while (getline(ss, item, ';')) {
        item = trim(item);
        if (!item.empty() && size < maxSize) {
            stringstream convert(item);
            int value;
            if (convert >> value) {
                result[size++] = value;
            }
        }
    }
}

// Helper function to check for invalid characters in dragon names (only A-Z, a-z, 0-9, space allowed)
bool hasInvalidChars(const string& str) {
    for (size_t i = 0; i < str.length(); ++i) {
        char c = str[i];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == ' ')) {
            return true;
        }
    }
    return false;
}

// Helper function to check for invalid characters in rider names (A-Z, a-z, 0-9, space, and !@#$%^&* allowed)
bool hasInvalidCharsInRiders(const string& str) {
    for (size_t i = 0; i < str.length(); ++i) {
        char c = str[i];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || 
              c == ' ' || c == '!' || c == '@' || c == '#' || c == '$' || 
              c == '%' || c == '^' || c == '&' || c == '*')) {
            return true;
        }
    }
    return false;
}

// Helper function to count invalid characters in dragon types (only A-Z, a-z, space allowed)
int countInvalidCharsInTypes(const string& str) {
    int count = 0;
    for (size_t i = 0; i < str.length(); ++i) {
        char c = str[i];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == ' ')) {
            count++;
        }
    }
    return count;
}

// Helper function to count consecutive spaces
int countConsecutiveSpaces(const string& str) {
    int count = 0;
    for (size_t i = 1; i < str.length(); ++i) {
        if (str[i] == ' ' && str[i - 1] == ' ') {
            count++;
        }
    }
    return count;
}

// Helper function to map dragon type to integer
int mapDragonType(const string& type) {
    if (type == "Night Fury") return 1;
    if (type == "Deadly Nadder") return 2;
    if (type == "Monstrous Nightmare") return 3;
    if (type == "Gronckle") return 4;
    if (type == "Hideous Zippleback") return 5;
    return 1; // Default to Night Fury
}

// Helper function to validate and adjust integer within range
int adjustToRange(int value, int minVal, int maxVal) {
    if (value < minVal) return minVal;
    if (value > maxVal) return maxVal;
    return value;
}

int readFile(const string filename, Dragon dragons[], int dragonDamages[5], int &N)
{
    // Check file extension
    if (filename.length() < 4 || filename.substr(filename.length() - 4) != ".txt") {
        return 2;
    }

    // Open file
    ifstream file(filename.c_str());
    if (!file.is_open()) {
        return 3;
    }

    // Read all lines
    string lines[7];
    int lineCount = 0;
    string line;
    while (lineCount < 7 && getline(file, line)) {
        lines[lineCount++] = trim(line);
    }
    file.close();

    // Check if we have exactly 7 lines
    if (lineCount != 7) {
        return 4;
    }

    // Parse arrays
    string dragonNames[MAX_DRAGONS];
    string dragonTypes[MAX_DRAGONS];
    int temperaments[MAX_DRAGONS];
    int ammoCounts[MAX_DRAGONS];
    string riderNames[MAX_DRAGONS];
    int damages[5];
    
    int nameSize, typeSize, tempSize, ammoSize, riderSize, damageSize;
    
    parseStringArray(lines[0], dragonNames, nameSize);
    parseStringArray(lines[1], dragonTypes, typeSize);
    parseIntArray(lines[2], temperaments, tempSize, MAX_DRAGONS);
    parseIntArray(lines[3], ammoCounts, ammoSize, MAX_DRAGONS);
    parseIntArray(lines[4], damages, damageSize, 5);
    parseStringArray(lines[5], riderNames, riderSize);
    
    // Parse N from line 6
    stringstream ssN(lines[6]);
    if (!(ssN >> N) || N < 1) {
        return 4;
    }

    // Validate array sizes
    if (nameSize != N) return 5;
    if (typeSize != N) return 6;
    if (tempSize != N) return 7;
    if (ammoSize != N) return 8;
    if (damageSize != 5) return 9;
    if (riderSize != N) return 10;

    // Check for invalid characters in dragonNames
    for (int i = 0; i < N; ++i) {
        if (hasInvalidChars(dragonNames[i])) {
            return 100 + i;
        }
    }

    // Count invalid characters in dragonTypes
    int totalInvalidChars = 0;
    for (int i = 0; i < N; ++i) {
        totalInvalidChars += countInvalidCharsInTypes(dragonTypes[i]);
    }
    if (totalInvalidChars > 0) {
        return 500 + totalInvalidChars;
    }

    // Check for consecutive spaces in riderNames
    for (int i = 0; i < N; ++i) {
        if (countConsecutiveSpaces(riderNames[i]) > 0) {
            return 900 + i;
        }
    }

    // Count total consecutive spaces in dragonNames
    int totalConsecutiveSpaces = 0;
    for (int i = 0; i < N; ++i) {
        totalConsecutiveSpaces += countConsecutiveSpaces(dragonNames[i]);
    }
    if (totalConsecutiveSpaces > 0) {
        return 1000 + totalConsecutiveSpaces;
    }

    // Populate dragonDamages array (clamp values to [0, 1000])
    for (int i = 0; i < 5; ++i) {
        dragonDamages[i] = adjustToRange(damages[i], 0, 1000);
    }

    // Populate dragons array
    for (int i = 0; i < N; ++i) {
        dragons[i].dragonNames = dragonNames[i];
        dragons[i].dragonTypes = mapDragonType(dragonTypes[i]);
        dragons[i].dragonTemperament = adjustToRange(temperaments[i], 0, 10);
        dragons[i].ammoCounts = adjustToRange(ammoCounts[i], 0, 1000);
        dragons[i].riderNames = riderNames[i];
    }

    return 1; // Success
}

// Task 2
string findKthStrongestDragon(Dragon dragons[], int dragonDamages[5], int N, int T)
{
    string strongestDragonName = "None";
    float maxPower = -1;
    
    for (int i = 0; i < N; ++i) {
        // Check if dragon meets temperament threshold
        if (dragons[i].dragonTemperament >= T) {
            float power = 0;
            int dragonType = dragons[i].dragonTypes;
            int ammo = dragons[i].ammoCounts;
            int temperament = dragons[i].dragonTemperament;
            int damage = dragonDamages[dragonType - 1]; // dragonType is 1-5, array is 0-4
            
            // Calculate power based on dragon type
            switch (dragonType) {
                case 1: // Night Fury
                    power = (ammo * damage) + temperament * 3;
                    break;
                case 2: // Deadly Nadder
                    power = (ammo * damage) + temperament * 2;
                    break;
                case 3: // Monstrous Nightmare
                    power = (ammo * damage) + temperament;
                    break;
                case 4: // Gronckle
                    power = (ammo * damage) + temperament / 2.0;
                    break;
                case 5: // Hideous Zippleback
                    power = (ammo * damage * 0.9) + temperament * 1.5;
                    break;
                default:
                    // Should not happen if dragonType is properly mapped
                    power = (ammo * damage) + temperament * 3; // Default to Night Fury formula
                    break;
            }
            
            // Check if this dragon has higher power (first one wins if tied)
            if (power > maxPower) {
                maxPower = power;
                strongestDragonName = dragons[i].dragonNames;
            }
        }
    }
    
    return strongestDragonName;
}

// Task 3.1
void compatibilityCheck(Dragon dragons[], string warriorName, int warriorSkill)
{
    // Print header at the beginning of each compatibilityCheck call
    cout << "Warrior      Dragon        Compatibility    Review" << endl;
    
    // Use the global variable N to know how many dragons are valid
    for (int i = 0; i < N; ++i) {
        // Calculate compatibility using the given formula
        float compatibility = (10 - abs(dragons[i].dragonTemperament - warriorSkill)) / 2.0;
        
        // Call printCompatibilityTable to display the result
        printCompatibilityTable(warriorName, dragons[i].dragonNames, compatibility);
    }
}

void printCompatibilityTable(string fighterName, string dragonName, float compatibility)
{
    string result = (compatibility > 4) ? "Compatible" : "Not Compatible";

    cout << left << setw(13) << fighterName
         << setw(14) << dragonName
         << setw(17) << fixed << setprecision(2) << compatibility
         << result << endl;
}

// Task 3.2
void buddyMatching(Dragon dragons[], string warriors[][3])
{
    cout << "Warrior      Dragon        Compatibility    Review" << endl;
    // Track which dragons are already taken
    bool dragonTaken[N] = {false};
    // For each warrior (in order), find the best available dragon
    for (int w = 0; w < N; ++w) {
        string warriorName = warriors[w][0];
        int warriorSkill = 0;
        // Convert warrior skill from string to int
        if (!warriors[w][1].empty()) {
            stringstream ss(warriors[w][1]);
            ss >> warriorSkill;
        }
        // Find the best available dragon for this warrior
        int bestDragonIndex = -1;
        float bestCompatibility = -1e9;
        // Check all valid dragons (use global N) to find the best available one
        for (int d = 0; d < N; ++d) {
            // Skip if this dragon is already taken
            if (dragonTaken[d]) {
                continue;
            }
            // Calculate compatibility using the same formula as in compatibilityCheck
            float compatibility = (10 - abs(dragons[d].dragonTemperament - warriorSkill)) / 2.0;
            // Check if this is the best dragon so far
            // Priority: higher compatibility score, or if equal, earlier position in list (lower index)
            if (bestDragonIndex == -1 || compatibility > bestCompatibility) {
                bestCompatibility = compatibility;
                bestDragonIndex = d;
            }
            // If compatibility is equal, we keep the current bestDragonIndex (earlier in list)
            // because we iterate from d=0 to d=N-1, so earlier dragons are checked first
        }
        // Chỉ in ra nếu compatibility > 4
        if (bestDragonIndex != -1 && bestCompatibility > 4) {
            dragonTaken[bestDragonIndex] = true;
            printCompatibilityTable(warriorName, dragons[bestDragonIndex].dragonNames, bestCompatibility);
        }
    }
}

// Task 4
void computeChallengeTime(string warriors[][3], int map[10][10]) {
    string names[N];
    int times[N];
    int count = 0;

    // Process each warrior
    for (int i = 0; i < N; ++i) {
        int warriorID = stoi(warriors[i][2]);
        int totalTime = 0;
        bool picked[10][10] = {false}; // Track collected items

        // Mô phỏng từng bước di chuyển zigzag
        int nstuck = 0; 
        int stepCount = 0;
        for (int r = 0; r < 10; ++r) {
            int start = (r % 2 == 0) ? 0 : 9;
            int end = (r % 2 == 0) ? 10 : -1;
            int step = (r % 2 == 0) ? 1 : -1;
            for (int c = start; c != end; c += step) {
                int cellID = (r + c) % 5;
                int itemCode = map[r][c];

                // Nếu là vật phẩm của chiến binh và chưa nhặt
                if (itemCode == warriorID && !picked[r][c] && cellID != warriorID) {
                    int back = abs((r + c * 2) - 1) * 5;
                    totalTime += back;
                    if(r == 9 && c == 0) {
                        nstuck++;
                        continue;
                    }
                    int go = 0;
                    if((r % 2 == 0 && c == 9) || (r % 2 != 0 && c == 0)) {
                        go = (1 + ((r + 1) + c * 2)) * 5;
                    } 
                    else {
                        go = (1 + (r + (c + step) * 2)) * 5;
                    }
                    totalTime += go;
                    picked[r][c] = true;
                    nstuck++;

                    continue;
                }
                // Không nhặt vật phẩm, chỉ di chuyển sang ô tiếp theo
                stepCount++;
            }
        }
        totalTime += (stepCount + nstuck) * 5;

        names[count] = warriors[i][0];
        times[count] = totalTime;
        count++;
    }

    // Sort by time (ascending), stable: nếu thời gian bằng nhau thì giữ nguyên thứ tự đầu vào
    for (int i = 0; i < count - 1; ++i) {
        for (int j = count - 1; j > i; --j) {
            if (times[j] < times[j-1]) {
                swap(times[j], times[j-1]);
                swap(names[j], names[j-1]);
            }
        }
    }

    // Print top 4 warriors
    cout << left << setw(15) << "Warrior" << "Total time (secs)" << endl;
    for (int i = 0; i < 4 && i < count; ++i) {
        cout << left << setw(15) << names[i] << times[i] << endl;
    }
}

// Task 5.1
void fighterDamage(Dragon dragons[], string warriors[][3], int teamsDamage[])
{
    for (int i = 0; i < N; ++i) {
        int warriorSkill = 0;
        if (!warriors[i][1].empty()) {
            stringstream ss(warriors[i][1]);
            ss >> warriorSkill;
        }
        int dragonType = dragons[i].dragonTypes;
        int dragonDamage = dragonDamages[dragonType - 1];
        int dragonAmmo = dragons[i].ammoCounts;
        string dragonName = dragons[i].dragonNames;

        int damage = (dragonDamage * dragonAmmo) + (warriorSkill * 5);
        teamsDamage[i] = damage;

        cout << warriors[i][0] << "-" << dragonName << ": damage = " << damage << endl;
    }
}

// Task 5.2
void findHeritageLocation(int  map[10][10], int &heritageX, int &heritageY) {
    heritageX = -1;
    heritageY = -1;
    for (int i = 0; i < 10; ++i) {
        // Tìm giá trị nhỏ nhất trong hàng i
        int minVal = map[i][0];
        int minCol = 0;
        for (int j = 1; j < 10; ++j) {
            if (map[i][j] < minVal) {
                minVal = map[i][j];
                minCol = j;
            }
        }
        // Kiểm tra minVal có phải là lớn nhất trong cột minCol không
        bool isSaddle = true;
        for (int k = 0; k < 10; ++k) {
            if (map[k][minCol] > minVal) {
                isSaddle = false;
                break;
            }
        }
        if (isSaddle) {
            heritageX = i;
            heritageY = minCol;
            return;
        }
    }
}

void findKeyLocation(int map[10][10], int &keyX, int &keyY) {
    int maxSum = -1e9;
    keyX = -1;
    keyY = -1;
    // Duyệt tất cả các ma trận con 3x3
    for (int i = 0; i <= 10 - 3; ++i) {
        for (int j = 0; j <= 10 - 3; ++j) {
            int sum = 0;
            for (int r = i; r < i + 3; ++r) {
                for (int c = j; c < j + 3; ++c) {
                    sum += map[r][c];
                }
            }
            if (sum > maxSum) {
                maxSum = sum;
                keyX = i + 1; // trung tâm của 3x3
                keyY = j + 1;
            }
        }
    }
}

void totalTime(int map[10][10], int warriorDamage, int HP) {
    int totalTime = 0;
    string path = "";
    bool dragonCells[10][10] = {false}; // Track if dragon cells have been used

    int keyX, keyY, heritageX, heritageY;
    findKeyLocation(map, keyX, keyY);
    findHeritageLocation(map, heritageX, heritageY);

    // Rồng ảo thuật thời gian (trên biên, mạnh nhất)
    int timeDragonX = -1, timeDragonY = -1;
    int maxBorderValue = -1;
    for (int i = 0; i < 10; ++i) {
        int coords[4][2] = {{0, i}, {9, i}, {i, 0}, {i, 9}};
        for (int k = 0; k < 4; ++k) {
            int r = coords[k][0], c = coords[k][1];
            if (map[r][c] >= 1 && map[r][c] <= 200 && map[r][c] > maxBorderValue) {
                maxBorderValue = map[r][c];
                timeDragonX = r;
                timeDragonY = c;
            }
        }
    }

    // Rồng đảo lộn trật tự (đỉnh núi cuối)
    int reverseDragonX = -1, reverseDragonY = -1;
    for (int i = 1; i < 9; ++i) {
        for (int j = 1; j < 9; ++j) {
            int val = map[i][j];
            if (val >= 1 && val <= 200 &&
                val > map[i-1][j] && val > map[i+1][j] &&
                val > map[i][j-1] && val > map[i][j+1]) {
                reverseDragonX = i;
                reverseDragonY = j;
            }
        }
    }

    bool gotKey = false, gotTreasure = false;
    int r = 0, c = 0;
    bool needPhase2 = false; // Track if we need to return to treasure after getting key
    bool justmeetspecialCell = false; // Track if we meet special cell condition

    // Phase 1: Move forward until we have both key and treasure
    while (HP > 0 && !(gotKey && gotTreasure)) {
        // Add current position to path
        path += "(" + to_string(r) + "," + to_string(c) + ")";
        
        int cellValue = map[r][c];
        
        if(justmeetspecialCell){
            justmeetspecialCell = false; // Reset after processing special cell
            // Calculate next position (forward zigzag) and move there directly
            int nextR = r, nextC = c;
            if (r % 2 == 0) { // Even row, move right
                if (c < 9) {
                    nextC = c + 1;
                } else {
                    nextR = r + 1;
                }
            } else { // Odd row, move left
                if (c > 0) {
                    nextC = c - 1;
                } else {
                    nextR = r + 1;
                }
            }
            
            if (nextR >= 10) break; // End of map
            
            r = nextR;
            c = nextC;
            continue; // Process the new position in next iteration
        }
        // Process current cell
        if (r == keyX && c == keyY) {
            if (!gotKey) {
                gotKey = true;
                totalTime += 2;
                // If we already have treasure, we're done. If not, we need to find it.
                if (gotTreasure) {
                    needPhase2 = true; // We had treasure before key, need to return
                }
            } else {
                totalTime += 2; // Already have key, treat as normal cell
            }
        }
        else if (r == heritageX && c == heritageY) {
            if (!gotTreasure) {
                gotTreasure = true;
                totalTime += 2;
            } else {
                totalTime += 2; // Already have treasure, treat as normal cell
            }
        }
        else if (cellValue == 0) {
            totalTime += 2;
        }
        else if (cellValue >= 1 && cellValue <= 200) {
            bool isTimeDragon = (r == timeDragonX && c == timeDragonY && !dragonCells[r][c]);
            bool isReverseDragon = (r == reverseDragonX && c == reverseDragonY && !dragonCells[r][c]);
            
            if (isTimeDragon) {
                totalTime += 10;
                dragonCells[r][c] = true;
                if (warriorDamage < cellValue) {
                    HP -= 2;
                    // Move back one row up, same column
                    if (r > 0) {
                        r--;
                    } else {
                        r = 0;
                        c = 0;
                    }
                    justmeetspecialCell = true;
                    continue;
                }
            }
            else if (isReverseDragon) {
                totalTime += 10;
                dragonCells[r][c] = true;
                if (warriorDamage < cellValue) {
                    HP -= 2;
                    // Swap coordinates [row][col] -> [col][row]
                    int temp = r;
                    r = c;
                    c = temp;
                    // Ensure coordinates are within bounds
                    if (r >= 10) r = 9;
                    if (c >= 10) c = 9;
                    if (r < 0) r = 0;
                    if (c < 0) c = 0;
                    justmeetspecialCell = true;
                    continue;
                }
            }
            else {
                if (!dragonCells[r][c]) {
                    totalTime += 5;
                    dragonCells[r][c] = true;
                    if (warriorDamage < cellValue) {
                        HP -= 1;
                    }
                } else {
                    totalTime += 2;
                }
            }
        }
        
        if (HP <= 0) break;
        if (gotKey && gotTreasure) break;

        // Calculate next position (forward zigzag)
        int nextR = r, nextC = c;
        if (r % 2 == 0) { // Even row, move right
            if (c < 9) {
                nextC = c + 1;
            } else {
                nextR = r + 1;
            }
        } else { // Odd row, move left
            if (c > 0) {
                nextC = c - 1;
            } else {
                nextR = r + 1;
            }
        }
        
        if (nextR >= 10) break; // End of map
        
        r = nextR;
        c = nextC;
    }
    
    // Phase 2: Only if we need to return to treasure after getting key
    if (HP > 0 && gotKey && needPhase2) {
        bool foundTreasureInPhase2 = false;
        
        while (HP > 0 && !foundTreasureInPhase2) {
            // Calculate next position (reverse zigzag)
            int nextR = r, nextC = c;
            if (r % 2 == 0) { // Even row, move left
                if (c > 0) {
                    nextC = c - 1;
                } else {
                    nextR = r - 1;
                }
            } else { // Odd row, move right
                if (c < 9) {
                    nextC = c + 1;
                } else {
                    nextR = r - 1;
                }
            }
            
            if (nextR < 0) break; // Beginning of map
            
            r = nextR;
            c = nextC;
            
            // Add current position to path
            path += "(" + to_string(r) + "," + to_string(c) + ")";
            
            int cellValue = map[r][c];
            
            // Process current cell
            if (r == heritageX && c == heritageY) {
                foundTreasureInPhase2 = true;
                totalTime += 2;
                break;
            }
            else if (cellValue == 0) {
                totalTime += 2;
            }
            else if (cellValue >= 1 && cellValue <= 200) {
                if (!dragonCells[r][c]) {
                    totalTime += 5;
                    dragonCells[r][c] = true;
                    if (warriorDamage < cellValue) {
                        HP -= 1;
                    }
                } else {
                    totalTime += 2;
                }
            }
            
            if (HP <= 0) break;
        }
    }

    // Output results
    if (HP <= 0) {
        cout << "Warrior defeated! Challenge failed!" << endl;
    }
    cout << "Total time: " << totalTime << " (sec)" << endl;
    cout << "Remaining HP: " << HP << endl;
    cout << "Path: " << path << endl;
}


////////////////////////////////////////////////
/// END OF STUDENT'S ANSWER
////////////////////////////////////////////////