
class Solution {
public:
    vector<int> singleNumber(vector<int>& nums) {

        int xorAll = 0;

        // Step 1: XOR all numbers
        for (int num : nums) {
            xorAll ^= num;
        }

        // Step 2: Find rightmost set bit safely
        unsigned int x = static_cast<unsigned int>(xorAll);

        unsigned int diffBit = x & (~x + 1u);

        int a = 0;
        int b = 0;

        // Step 3: Divide numbers into two groups
        for (int num : nums) {

            if ((static_cast<unsigned int>(num) & diffBit) != 0) {
                a ^= num;
            }
            else {
                b ^= num;
            }
        }

        return {a, b};
    }
};
