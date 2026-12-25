from collections import deque
import random

def maxflow(n, s_set, t_set):
    N=n*n
    li=lambda x,y: 1+(x*n+y)
    ri=lambda x,y: 1+N+(x*n+y)
    graph=[[] for _ in range(2*N+2)]
    def add(u,v,c):
        graph[u].append([v,c,len(graph[v])]); graph[v].append([u,0,len(graph[u])-1])
    src=0; snk=2*N+1
    for x in range(n):
        for y in range(n):
            add(src, li(x,y), 2-(1 if (x,y) in t_set else 0))
            for (u,v) in ((x,y),((x+1)%n,y),(x,(y+1)%n)):
                add(li(x,y), ri(u,v), 1)
            add(ri(x,y), snk, 2-(1 if (x,y) in s_set else 0))
    flow=0
    while True:
        level=[-1]*(2*N+2); level[src]=0; q=deque([src])
        while q:
            u=q.popleft()
            for v,c,r in graph[u]:
                if c>0 and level[v]<0: level[v]=level[u]+1; q.append(v)
        if level[snk]<0: break
        it=[0]*(2*N+2)
        def dfs(u,f):
            if u==snk: return f
            while it[u]<len(graph[u]):
                e=graph[u][it[u]]; v,c,r=e
                if c>0 and level[v]==level[u]+1:
                    ret=dfs(v,min(f,c))
                    if ret: e[1]-=ret; graph[v][r][1]+=ret; return ret
                it[u]+=1
            return 0
        while True:
            f=dfs(src,10**9)
            if not f: break
            flow+=f
    return flow

B0={(-2,3),(-1,2),(-1,3),(0,1),(0,2),(0,3)}
A7={(0,1),(-1,1),(0,2),(-1,2),(-2,2),(-1,3),(-2,3)}
Ab={(-2,3):{(0,1),(-1,1),(0,2),(-1,3),(-1,2)},(0,1):{(0,2),(-2,3),(-1,3),(-1,2),(-2,2)},(0,3):{(0,1),(-1,1),(-2,3),(-1,2),(-2,2)}}
for n in (5,6):
    N=n*n; random.seed(7)
    fp=[]
    while len(fp)<120:
        b=random.choice(list(B0)); dx=random.randrange(n); dy=random.randrange(n)
        S={((x+dx)%n,(y+dy)%n) for x,y in (B0-{b})}
        A={((x+dx)%n,(y+dy)%n) for x,y in Ab.get(b,A7)}
        comp=[(x,y) for x in range(n) for y in range(n) if (x,y) not in A]
        fp.append((S,set(random.sample(comp,5))))
    bad=sum(1 for s,t in fp if maxflow(n,s,t)>=2*N-5)
    print('n',n,'F* samples violated?',len(fp)-bad,'of',len(fp))
    rb=rv=0
    for _ in range(60):
        s=set(random.sample([(x,y) for x in range(n) for y in range(n)],5))
        t=set(random.sample([(x,y) for x in range(n) for y in range(n)],5))
        (rb:=rb+1) if maxflow(n,s,t)>=2*N-5 else (rv:=rv+1)
    print('n',n,'random pairs feasible',rb,'violated',rv)
