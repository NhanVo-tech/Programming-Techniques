/*
* Ho Chi Minh City University of Technology
* Faculty of Computer Science and Engineering
* Initial code for Assignment 1
* Programming Fundamentals Summer 2025
* Date: 13.07.2025
*/

// The library here is concretely set, students are not allowed to include any other libraries.

#include "dragon.h"

// Define the global variables declared as extern in dragon.h
// Dragon dragons[MAX_DRAGONS];
// int dragonDamages[5] = {0};
// int N = 0;

void printDragon(const Dragon& d) {
    cout << "Name: " << d.dragonNames
         << ", Type: " << d.dragonTypes
         << ", Temperament: " << d.dragonTemperament
         << ", Ammo: " << d.ammoCounts
         << ", Rider: " << d.riderNames << endl;
}

int main() {
    // cout << "readFile result: " << result << endl;
    // cout << "N: " << N << endl;

    // for (int i = 0; i < N; ++i) {
    //     printDragon(dragons[i]);
    // }

    // cout << "Dragon Damages: ";
    // for (int i = 0; i < 5; ++i) {
    //     cout << dragonDamages[i] << " ";
    // }
    // cout << endl;

    // // // Test Task 2: Find strongest dragon
    // // cout << "\n=== Testing Task 2: findKthStrongestDragon ===" << endl;
    // // int testThresholds[] = {5, 6, 7, 8, 9, 10, 15};
    // // int numTests = sizeof(testThresholds) / sizeof(testThresholds[0]);
    
    // // for (int i = 0; i < numTests; ++i) {
    // //     int T = testThresholds[i];
    // //     string strongest = findKthStrongestDragon(dragons, dragonDamages, N, T);
    // //     cout << "Strongest dragon with temperament >= " << T << ": " << strongest << endl;
    // // }

    // // Test Task 3.1: Compatibility Check
    // // cout << "\n=== Testing Task 3.1: compatibilityCheck ===" << endl;
    // // string testWarrior = "TestWarrior";
    // // int testSkill = 7;
    // // cout << "Testing compatibility for warrior '" << testWarrior << "' with skill " << testSkill << ":" << endl;
    // // compatibilityCheck(dragons, testWarrior, testSkill);

    // // // Test printCompatibilityTable function directly
    // // cout << "\n=== Testing printCompatibilityTable() function directly ===" << endl;
    // // cout << "Testing individual compatibility calculations:" << endl;
    
    // // // Test with different warrior skills against the first dragon
    // // if (N > 0) {
    // //     string testDragonName = dragons[0].dragonNames;
    // //     int dragonTemp = dragons[0].dragonTemperament;
        
    // //     cout << "\nTesting against " << testDragonName << " (temperament: " << dragonTemp << "):" << endl;
        
    // //     // Test with skills that would give different compatibility results
    // //     int testSkills[] = {1, 5, 7, 9, 10};
    // //     for (int i = 0; i < 5; ++i) {
    // //         int skill = testSkills[i];
    // //         float compatibility = (10 - abs(dragonTemp - skill)) / 2.0;
        
    // //         printCompatibilityTable("Warrior" + to_string(skill), testDragonName, compatibility);
    // //     }
    // // }

    // // Test Task 3.2: Buddy Matching
    // cout << "\n=== Testing Task 3.2: buddyMatching ===" << endl;
    
    // // Create a test warriors array
    // string testWarriors[MAX_DRAGONS][3];
    
    // // Initialize all warriors as empty
    // for (int i = 0; i < MAX_DRAGONS; ++i) {
    //     testWarriors[i][0] = "";
    //     testWarriors[i][1] = "";
    //     testWarriors[i][2] = "";
    // }
    
    // // Add some test warriors
    // testWarriors[0][0] = "Alice";     // Name
    // testWarriors[0][1] = "8";         // Skill
    // testWarriors[0][2] = "W001";      // ID
    
    // testWarriors[1][0] = "Bob";
    // testWarriors[1][1] = "7";
    // testWarriors[1][2] = "W002";
    
    // testWarriors[2][0] = "Charlie";
    // testWarriors[2][1] = "6";
    // testWarriors[2][2] = "W003";
    
    // cout << "Testing buddy matching with warriors:" << endl;
    // cout << "Alice (skill 8), Bob (skill 6), Charlie (skill 9)" << endl;
    // cout << "\nMatching results:" << endl;
    
    // // Call buddyMatching - it now handles both logic and printing
    // buddyMatching(dragons, testWarriors);

    // cout << readFile("tnc_tc_01_input.txt", dragons, dragonDamages, N) << endl;
    // cout << readFile("tnc_tc_02_input.txt", dragons, dragonDamages, N) << endl;
    // cout << readFile("tnc_tc_03_input.txt", dragons, dragonDamages, N) << endl;
    // cout << readFile("tnc_tc_04_input.txt", dragons, dragonDamages, N) << endl;
    // cout << readFile("tnc_tc_05_input.txt", dragons, dragonDamages, N) << endl;
    // cout << readFile("tnc_tc_06_input.txt", dragons, dragonDamages, N) << endl;
    // cout << readFile("tnc_tc_07_input.txt", dragons, dragonDamages, N) << endl;
    // cout << readFile("tnc_tc_08_input.txt", dragons, dragonDamages, N) << endl;
    // cout << readFile("tnc_tc_09_input.txt", dragons, dragonDamages, N) << endl;
    // cout << readFile("tnc_tc_11_input.txt", dragons, dragonDamages, N) << endl;
    // compatibilityCheck(dragons, "Hiccup", 6);
    // cout << readFile("tnc_tc_12_input.txt", dragons, dragonDamages, N) << endl;
    // compatibilityCheck(dragons, "Astrid", 2);

        
    // cout << readFile("tnc_tc_12_input.txt", dragons, dragonDamages, N) << endl;
    // string warriors_14[3][3] = {
    //     {"Valka", "10", "0"},
    //     {"Eret", "6", "1"},
    //     {"Gobber", "4", "2"},
    // };
    // buddyMatching(dragons, warriors_14);

	
int map_19[10][10] = {
      {10, 20, 30, 40, 50, 60, 70, 80, 90, 100},
      {15, 25, 35, 45, 55, 65, 75, 85, 95, 105},
      {12, 22, 32, 42, 52, 62, 72, 82, 92, 175},
      {118, 128, 138, 50, 58, 68, 78, 88, 98, 108},
      {14, 24, 34, 44, 54, 64, 74, 84, 94, 104},
      {19, 29, 39, 49, 59, 69, 79, 89, 99, 109},
      {11, 21, 31, 41, 51, 61, 71, 81, 91, 101},
      {16, 26, 36, 46, 56, 66, 76, 186, 96, 106},
      {17, 27, 37, 47, 57, 67, 196, 87, 90, 107},
      {11, 23, 33, 43, 53, 63, 73, 153, 93, 170}};

  int playerDamage_19 = 150;
  totalTime(map_19, playerDamage_19, 20);
  
// "(Kết quả cuối cùng được chỉnh sửa - giữ nguyên 627s)

// Về ví dụ 4.16 trong đề, tổng thời gian sẽ là 627s.
// (0,0)(0,1)(0,2) —> ...(2,7)(2,8): 29 * 5 == 145
// (2,9) Time Dragon: 155, di chuyển đến (1,9)
// (1,9)(1,8)(1,7) —> ...(3,5)(3,4): 19 x 2 + 6 x 5 + 155 == 223
// (3,3) Herritage: 225
// (3,2)(3,1)(3,0) —> ...(8,4)(8,5): 49 x 5 + 225 == 470
// (8,6) Reverse Dragon: 480, di chuyển đến (6,8)
// (6,8)(6,9)(7,9)... —> ...(8,6)(8,7): 18 x 2 + 5 (tại 8,7) + 480 == 521
// (8,8) Key: 523
// (8,7)(8,6)(8,5) —> ...(3,4)(3,3): 52 x 2 + 523 == 627"

  return 0;
}
