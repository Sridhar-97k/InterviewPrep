/*
 * LeetCode 151 - Reverse Words in a String
 * https://leetcode.com/problems/reverse-words-in-a-string/
 *
 * Reverse the order of the words while producing single spaces between words
 * and no leading or trailing spaces.
 *
 * Example:
 *   Input: s = "the sky is blue"
 *   Output: "blue is sky the"
 *   Why: The four words appear in reverse order.
 */

#include<string>
#include<algorithm>
#include<vector>
#include<iostream>
#include<regex>

class ReverseWordsInString {
public:

	std::string reverseWords(std::string s) {
		std::vector<std::string> words;
		std::regex rgx("\\s+");
		std::sregex_token_iterator iter(s.begin(),
			s.end(),
			rgx,
			-1);
		std::sregex_token_iterator end;
		for (; iter != end; ++iter) {
			//std::cout << *iter << '\n';
			std::string str = (*iter);
			if (!str.empty())
				words.push_back(*iter);
		}
		// words.erase(words.end()-1);
		reverse(words.begin(), words.end());
		//cout << "reversal done";
		std::string returnString;

		for (auto i = words.begin(); i < words.end(); i++)
		{
			returnString = returnString + *i + " ";
		}


		return  returnString = returnString.substr(0, returnString.size() - 1);

	};


public : int perform()
	{
		ReverseWordsInString solution;
		std::cout << "\"" << solution.reverseWords(" a good   example") << "\"" << std::endl;
		return 0;
	}
};

int main() {
	ReverseWordsInString solution;
	solution.perform();
	return 0;
}
