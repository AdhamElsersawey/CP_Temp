const int N=1e6+1;
ll n,q,a[N],b[N],T[N][20],Log[N];
ll merge(ll x,ll y)
{
    return (x | y);
}
void build()
{
    for(int i=0;i<n;i++)
    {
        T[i][0]=a[i];
    }
    for(int pw=1;(1<<pw)<=n;pw++)
    {
        for(int i=0;i+(1<<pw)<=n;i++)
        {
            T[i][pw]=merge(T[i][pw-1],T[i+(1<<(pw-1))][pw-1]);
        }
    }
}
ll query(int l,int r)
{
    if(r<l)
    {
        return LLONG_MAX;
    }
    int sz=r-l+1;
    ll ret=LLONG_MAX;
    for(int i=0;i<22;i++)
    {
        if((sz>>i)&1)
        {
            return merge(query(l+(1<<i),r),T[l][i]);
        }
    }
    return ret;
}
ll query2(int l,int r)
{
    int sz=r-l+1;
    int pw=Log[sz];
    return merge(T[l][pw],T[r-(1<<pw)+1][pw]);
}
void preCount()
{
    Log[1]=0;
    for(int i=2;i<N;i++)
    {
        Log[i]=Log[i>>1]+1;
    }
}