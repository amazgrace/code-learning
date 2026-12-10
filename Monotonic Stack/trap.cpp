class Solution {
public:
    int trap(vector<int>& height) {
        if (height.size() <=2) return 0;
        stack<int> st;
        st.push(0);
        int sum = 0;
        for (int i = 1; i < height.size(); ++i) {
            if (height[i] <= height[st.top()]) st.push(i);
            else {
                while (!st.empty() && height[i] > height[st.top()]) {
                    int top = st.top();
                    st.pop();
                    if (st.empty()) break;
                    int distance = i - st.top() - 1;
                    int bounded_height = min(height[i], height[st.top()]) - height[top];
                    sum += distance * bounded_height;
                }
                st.push(i);
            }
        }
        return sum;
    }
};