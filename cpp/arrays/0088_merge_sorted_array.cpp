/*
 * LeetCode 88 - Merge Sorted Array
 * https://leetcode.com/problems/merge-sorted-array/
 *
 * Merge two nondecreasing arrays into nums1, which has enough trailing space
 * to hold every element.
 *
 * Example:
 *   Input: nums1 = [1,2,3,0,0,0], m = 3, nums2 = [2,5,6], n = 3
 *   Output: nums1 = [1,2,2,3,5,6]
 *   Why: The first three values of nums1 and all of nums2 are merged in order.
 */

#include<vector>
#include<iostream>
using namespace std;

class VectorMergeSortedArray {
public:
	void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
		int i = 0, j = 0;
		if (m == 0) {
			nums1.resize(m, n);
			for (int i = 0; i < nums2.size(); i++)
				nums1.push_back(nums2[i]);
			return;
		}
		i = 0, j = 0;
		if (n != 0) {
			// nums1.resize(m,m+n);
			vector<int> temp;
			for (int x = 0; x < (m + n);) {

				bool value = nums1[i] <= nums2[j];
				if ((i < m) && value) {
					// cout << "pushing back first array element" <<nums1[i]<< endl;
					temp.push_back(nums1[i++]);
					x++;

				}

				else if ((j < n)) {
					//cout << "pushing back second array element"<<nums2[j]<< endl;
					temp.push_back(nums2[j++]);
					x++;

				}
			}

			nums1.clear();

			for (int i = 0; i < temp.size(); i++)
				nums1.push_back(temp[i]);
		}
	}





public: int perform()
{
	vector <int> m1;
	vector<int>m2;
	VectorMergeSortedArray solution;
	m1.push_back(1);
	m1.push_back(2);
	m1.push_back(3);
	m1.push_back(0);
	m1.push_back(0);
	m1.push_back(0);

	m2.push_back(2);
	m2.push_back(5);
	m2.push_back(6);
	solution.merge(m1, 3, m2, 3);
	return 0;

}
};

int main() {
	VectorMergeSortedArray solution;
	solution.perform();
	return 0;
}
