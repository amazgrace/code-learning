class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        stack<int> st;
        vector<int> result(nums1.size(), -1);
        if (nums1.empty() || nums2.empty()) {
            return result;
        }

        unordered_map<int, int> umap;
        for (int i = 0; i < nums1.size(); i++) {
            umap[nums1[i]] = i;
        }
        st.push(0);
        for (int i = 1; i < nums2.size(); i++) {
            if (nums2[i] < nums2[st.top()]) {
                st.push(i);
            } else if (nums2[i] == nums2[st.top()]) {
                st.push(i);
            } else {
                while (!st.empty() && nums2[i] > nums2[st.top()]) {
                    if (umap.find(nums2[st.top()]) != umap.end()) {
                        int index = umap[nums2[st.top()]];
                        result[index] = nums2[i];
                    } 
                    st.pop();
                    
                }
                st.push(i);
            }
        }
        return result;
    }
};