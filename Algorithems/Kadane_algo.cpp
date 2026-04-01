ll mx = 0;
ll curr = 0;
for (int i = 0; i < n; i++){
    curr = max(curr + v[i], v[i]);
    mx = max(mx, curr);
}