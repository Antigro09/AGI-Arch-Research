"use strict";
function networkPilot(){
  const F=["persistent","transfer","switch"],M=["fresh","stale","conflict","missing"];
  const ARMS=["joint","single","independent","passive","always","path_greedy","beam","target_union","no_probe","reset_truth"];
  const N=18,H=24,PRICE=2,B=8,EPS=1e-10;
  const ck=(x,m)=>{if(!x)throw Error(m)},avg=a=>a.reduce((s,x)=>s+x,0)/a.length;
  const pair=(a,b)=>a<b?[a,b]:[b,a],pk=(a,b)=>Math.min(a,b)*N+Math.max(a,b);
  function seed(f,c,j){return (0x7183ae45^Math.imul(f+1,0x9e3779b1)^Math.imul(c+1,0x85ebca77)^Math.imul(j+1,0xc2b2ae3d))>>>0}
  function rng(s){return ()=>{s=(Math.imul(s,1664525)+1013904223)>>>0;return s/4294967296}}
  function gen(f,c,j,R=rng(seed(f,c,j))){
    let map=new Map();for(let i=0;i<N;i++){let p=pair(i,(i+1)%N);map.set(pk(...p),p)}
    while(map.size<54){let a=Math.floor(R()*N),b=Math.floor(R()*N);if(a!==b)map.set(pk(a,b),pair(a,b))}
    let edges=[...map.values()].sort((a,b)=>pk(...a)-pk(...b)),cat=[],seen=new Set();
    while(cat.length<(f===1?16:8)){let a=Math.floor(R()*N),b=Math.floor(R()*N),k=pk(a,b);if(a!==b&&!seen.has(k)){seen.add(k);cat.push(pair(a,b))}}
    let p=Math.floor(R()*2),last=Math.floor(R()*2),law=Math.floor(R()*2**N),changed=false,rows=[];
    for(let t=0;t<H;t++){
      let off=f===1&&t>=12?8:0,goals=[off+Math.floor(R()*8),off+Math.floor(R()*8)],shift=Math.floor(R()*2),sensor=R(),e=Array.from({length:54},()=>R());
      rows.push({goals,shift,sensor,e,law,changed});let u=R(),newlaw=Math.floor(R()*2**N);changed=f===2&&u<1/12;if(changed)law=newlaw
    }return {edges,cat,p,last,rows}
  }
  function parity(w,a,b){return ((w>>>a)^(w>>>b))&1}
  function makeDSU(edges,eq){
    let parent=Array.from({length:N},(_,i)=>i),bits=new Uint8Array(N);
    function find(a){let z=0;while(parent[a]!==a){z^=bits[a];a=parent[a]}return [a,z]}
    for(let [q,y] of eq){let [u,v]=edges[q],[a,x]=find(u),[b,z]=find(v);if(a===b){if((x^z)!==y)return null}else{parent[a]=b;bits[a]=x^z^y}}
    let root=new Int8Array(N),rel=new Uint8Array(N);for(let i=0;i<N;i++){let [r,z]=find(i);root[i]=r;rel[i]=z}
    return {root,rel}
  }
  function comp(edges,eq,w){let d=makeDSU(edges,eq);ck(d,"inconsistent component");return {eq,w,...d}}
  function init(g){return [comp(g.edges,[],1)]}
  function known(c,p){let [u,v]=p;return c.root[u]===c.root[v]?c.rel[u]^c.rel[v]:null}
  function prob(cs,p){let z=0;for(let c of cs){let k=known(c,p);z+=c.w*(k===null?.5:k)}return z}
  function condition(g,cs,q,y){
    let out=[],mass=0;
    for(let c of cs){let k=known(c,g.edges[q]);if(k!==null&&k!==y)continue;let w=c.w*(k===null?.5:1);mass+=w;out.push(k===null?comp(g.edges,[...c.eq,[q,y]],w):{...c,w})}
    if(mass<EPS)return [0,null];for(let c of out)c.w/=mass;return [mass,out]
  }
  function hazard(g,cs){
    let merged=new Map();for(let c of cs){let key=c.eq.map(x=>x.join(":")).sort().join(",");let w=c.w*11/12;if(merged.has(key))merged.get(key).w+=w;else merged.set(key,{...c,w})}
    if(merged.has(""))merged.get("").w+=1/12;else merged.set("",comp(g.edges,[],1/12));return [...merged.values()]
  }
  // Exact joint posterior of two parity variables: independent unless the two
  // unordered component-root pairs coincide, in which case their XOR is fixed.
  function jointBits(cs,q,target){
    let out=[0,0,0,0];
    for(let c of cs){
      let a=known(c,q),b=known(c,target);
      if(a!==null&&b!==null){out[2*a+b]+=c.w;continue}
      if(a!==null){out[2*a]+=.5*c.w;out[2*a+1]+=.5*c.w;continue}
      if(b!==null){out[b]+=.5*c.w;out[2+b]+=.5*c.w;continue}
      let [u,v]=q,[s,t]=target,ru=c.root[u],rv=c.root[v],rs=c.root[s],rt=c.root[t];
      if((ru===rs&&rv===rt)||(ru===rt&&rv===rs)){let z=c.rel[u]^c.rel[v]^c.rel[s]^c.rel[t];out[z]+=.5*c.w;out[2+(1^z)]+=.5*c.w}
      else for(let k=0;k<4;k++)out[k]+=.25*c.w
    }return out
  }
  function terminal(g,cs,t,p,robust=false){
    let q=prob(cs,g.cat[g.rows[t].goals[p]]);
    let a=robust&&q>EPS&&q<1-EPS?0:q>.5+EPS?2:1;
    return {type:"a",id:a,v:robust?(q>EPS&&q<1-EPS?5:0):10*Math.min(q,1-q)}
  }
  function myopic(g,cs,t,p,b,n,seen,robust=false,force=false){
    let best=terminal(g,cs,t,p,robust);
    if(n>=2||b<2||(!force&&best.v<=2+EPS))return best;
    if(force)best={type:"a",id:0,v:Infinity};
    const pp=p^1,target=g.cat[g.rows[t].goals[pp]],last=n===1||b<4;
    let base=terminal(g,cs,t,pp,robust).v;
    for(let q=0;q<g.edges.length;q++){
      let fail=seen.includes(q)?0:.25,v;
      if(last){
        let z=jointBits(cs,g.edges[q],target);
        if(!robust)v=2+fail*base+(1-fail)*10*(Math.min(z[0],z[1])+Math.min(z[2],z[3]));
        else{let risks=[];if(fail)risks.push(base);for(let i=0;i<2;i++)if(z[2*i]+z[2*i+1]>EPS)risks.push(z[2*i]>EPS&&z[2*i+1]>EPS?5:0);v=2+Math.max(...risks)}
      }else{
        let costs=[],ev=0;
        if(fail){let z=myopic(g,cs,t,pp,b-2,n+1,[q],robust,false).v;costs.push(z);ev+=fail*z}
        for(let y=0;y<2;y++){let [m,post]=condition(g,cs,q,y);if(m>EPS){let z=myopic(g,post,t,pp,b-2,n+1,[q],robust,false).v;costs.push(z);ev+=(1-fail)*m*z}}
        v=2+(robust?Math.max(...costs):ev)
      }
      if(v<best.v-EPS)best={type:"q",id:q,v}
    }return best
  }
  function paths(g){
    let adj=Array.from({length:N},()=>[]);
    g.edges.forEach(([a,b],i)=>{adj[a].push([b,i]);adj[b].push([a,i])});
    return g.cat.map(([u,v])=>{
      let all=new Map();
      function visit(a,mask,es){if(a===v){let q=[...es].sort((x,y)=>x-y);all.set(q.join(","),q);return}
        if(es.length===4)return;
        for(let [z,e] of adj[a])if(!(mask&(1<<z)))visit(z,mask|(1<<z),[...es,e])
      }
      visit(u,1<<u,[]);return [...all.values()]
    })
  }
  const merge=(a,b)=>[...new Set([...a,...b])].sort((x,y)=>x-y);
  function search(g,cs,t,p,b,n,seen,arm,ps,f){
    if(b<2||n>=2)return {...terminal(g,cs,t,p),evals:0};
    const k=Math.floor(b/2),cap=arm==="beam"?512:256,cache=new Map(),connCache=new Map(),cands=new Map();
    const shift=Array.from({length:H-t},()=>0);for(let i=1;i<shift.length;i++)shift[i]=shift[i-1]^g.rows[t+i-1].shift;
    const hz=Array.from({length:H-t},(_,i)=>f===2?Math.pow(11/12,i):1);
    function conn(es){
      let key=es.join(",");if(connCache.has(key))return connCache.get(key);
      let ans=new Float64Array(g.cat.length);
      for(let c of cs){
        let parent=Array.from(c.root);
        const root=a=>{while(parent[a]!==a)a=parent[a];return a};
        for(let q of es){let [a,b]=g.edges[q];a=root(a);b=root(b);if(a!==b)parent[a]=b}
        for(let i=0;i<g.cat.length;i++){let [a,b]=g.cat[i];if(root(a)===root(b))ans[i]+=c.w}
      }
      connCache.set(key,ans);return ans
    }
    function score(es){
      let key=es.join(",");if(cache.has(key))return cache.get(key);
      if(cache.size>=cap)return Infinity;
      let covByPrefix=[];
      for(let r=0;r<=es.length;r++){
        let cov=new Float64Array(g.cat.length);
        for(let mask=0;mask<(1<<r);mask++){
          let prob=1,success=[];
          for(let j=0;j<r;j++){let pass=j===0&&seen.includes(es[j])?1:.75,yes=!!(mask&(1<<j));prob*=yes?pass:1-pass;if(yes)success.push(es[j])}
          if(prob>EPS){let v=conn(success);for(let i=0;i<v.length;i++)cov[i]+=prob*v[i]}
        }covByPrefix.push(cov)
      }
      let v=2*es.length;
      for(let i=0;i<H-t;i++){
        let count=Math.min(es.length,2-n+2*i),bank=p^(count%2)^shift[i],goal=g.rows[t+i].goals[bank];
        v-=5*hz[i]*covByPrefix[count][goal]
      }
      cache.set(key,v);cands.set(key,es);return v
    }
    let best=[],bestV=score([]);
    function add(es){if(es.length>k)return;let v=score(es);if(v<bestV-EPS){best=es;bestV=v}}
    let demand=new Float64Array(g.cat.length);
    for(let i=t;i<H;i++)for(let bank=0;bank<2;bank++)demand[g.rows[i].goals[bank]]+=hz[i-t]*.5;
    // Same target path seeds and cheap deterministic priority for both candidate and beam.
    let seeds=new Map();for(let i=0;i<ps.length;i++)if(demand[i]>0)for(let path of ps[i])if(path.length<=k){
      let key=path.join(",");seeds.set(key,{es:path,priority:(seeds.get(key)?.priority??0)+demand[i]/path.length})
    }
    let sorted=[...seeds.values()].sort((a,b)=>b.priority-a.priority||a.es.length-b.es.length||a.es.join(",").localeCompare(b.es.join(",")));
    for(let q=0;q<g.edges.length;q++)add([q]);
    const quota=arm==="beam"?220:128;
    for(let z of sorted.slice(0,quota))add(z.es);
    const ranked=()=>[...cands.values()].sort((a,b)=>cache.get(a.join(","))-cache.get(b.join(","))||a.length-b.length||a.join(",").localeCompare(b.join(",")));
    if(arm==="target_union"){
      let a=ranked().filter(x=>x.length).slice(0,32),b=sorted.slice(0,64).map(z=>z.es);
      for(let u of a)for(let v of b){if(cache.size>=cap)break;add(merge(u,v))}
    }else if(arm==="path_greedy"){
      for(let d=1;d<k;d++){let u=best;for(let q=0;q<g.edges.length&&cache.size<cap;q++)add(merge(u,[q]));if(best===u)break}
    }else{
      for(let d=1;d<k;d++){
        let tops=ranked().filter(x=>x.length===d).slice(0,24);
        for(let u of tops)for(let q=0;q<g.edges.length&&cache.size<cap;q++)add(merge(u,[q]));
      }
      // Spend remaining capacity on all other target-path seeds in priority order.
      for(let z of sorted)if(cache.size<cap)add(z.es)
    }
    return best.length?{type:"q",id:best[0],v:bestV,evals:cache.size,paths:sorted.length}:{...terminal(g,cs,t,p),evals:cache.size,paths:sorted.length}
  }
  function nuisance(c,t,p,last,r){
    let m=M[(c+t)%4];if(m==="missing")return [2,2,2];
    let a=m==="stale"?last:m==="conflict"?+(r.sensor>=.5):p^(r.sensor>=.8?1:0);
    if(c===3&&t>=12&&m==="fresh")a^=1;
    return [a,m==="conflict"?1-a:a,p]
  }
  function run(f,c,j,ai,g,ps){
    let name=ARMS[ai],p=g.p,last=g.last,b=B,cs=init(g),rows=[],evals=0,pathsSeen=0,flag=false,allEq=[],exclusions=0;
    for(let t=0;t<H;t++){
      let r=g.rows[t];if(name==="reset_truth"&&r.changed){cs=init(g);allEq=[];flag=false}
      let start=p,o=nuisance(c,t,p,last,r);if(o[0]!==2)last=o[0];
      let attempts=[],seen=[],a;
      while(true){
        let d;if(name==="passive")d=terminal(g,cs,t,p,true);
        else if(name==="no_probe")d=terminal(g,cs,t,p);
        else if(name==="always")d=myopic(g,cs,t,p,b,attempts.length,seen,true,attempts.length===0);
        else if(name==="joint"||name==="single"||name==="independent")d=myopic(g,cs,t,p,b,attempts.length,seen);
        else d=search(g,cs,t,p,b,attempts.length,seen,name==="reset_truth"?"target_union":name,ps,f);
        evals+=d.evals??0;pathsSeen+=d.paths??0;
        if(d.type==="a"){a=d.id;break}
        let q=d.id;ck(q>=0&&q<54&&attempts.length<2&&b>=2,"resource/legality");
        let erase=!seen.includes(q)&&r.e[q]<.25,y=erase?2:parity(r.law,...g.edges[q]);b-=2;p^=1;seen.push(q);attempts.push(3*q+y);
        if(y!==2){
          let [m,post]=condition(g,cs,q,y);ck(m>EPS&&post,"nonzero Bayesian posterior");cs=post;
          allEq.push([q,y]);if(!flag&&!makeDSU(g.edges,allEq))flag=true
        }
      }
      let truth=parity(r.law,...g.cat[r.goals[p]]),loss=a===0?5:a===truth+1?0:10;
      if(allEq.some(([q,y])=>parity(r.law,...g.edges[q])!==y))exclusions++;
      let next=p^r.shift;
      rows.push([c,j,ai,t,start,o[0]+3*o[1]+9*o[2],attempts,a,p,next,b,loss,+flag]);p=next;
      if(f===2)cs=hazard(g,cs)
    }
    return {rows,evals,pathsSeen,exclusions}
  }
  // Independent replay uses integer modular RNG and a separate direct graph/parity scorer.
  function replay(f,records){
    let state=null,tot={decisions:0,attempts:0,erasures:0,paid:0,regret:0,wrong:0,coverage:0,bank_changes:0,masked_charge_cost:0,masked_charge_decisions:0,history_swap_cost:0};
    for(let z of records){
      let [c,j,ai,t,start,o,attempts,a,pAfter,next,b,loss,flag]=z;
      if(t===0){
        let s=BigInt(seed(f,c,j));const R=()=>{s=(1664525n*s+1013904223n)%4294967296n;return Number(s)/4294967296};
        let g=gen(f,c,j,R);state={g,c,j,ai,t:0,p:g.p,last:g.last,b:8,flag:false,swap:init(g)}
      }
      ck(state.c===c&&state.j===j&&state.ai===ai&&state.t===t&&state.p===start,"replay order");
      let g=state.g,r=g.rows[t],m=M[(c+t)%4],ex;
      if(m==="missing")ex=[2,2,2];else{
        let x=m==="stale"?state.last:m==="conflict"?+(r.sensor>=.5):(state.p+(r.sensor>=.8?1:0))%2;
        if(c===3&&t>=12&&m==="fresh")x=1-x;ex=[x,m==="conflict"?1-x:x,state.p];state.last=x
      }
      ck(o===ex[0]+3*ex[1]+9*ex[2],"nuisance");
      let seen=new Set(),cost=0;ck(attempts.length<=2,"attempt cap");
      const bit=(u,v)=>((Math.floor(r.law/2**u)%2)+(Math.floor(r.law/2**v)%2))%2;
      for(let code of attempts){
        let q=Math.floor(code/3),y=code%3;ck(q>=0&&q<54,"legal q");
        let erase=!seen.has(q)&&r.e[q]<.25;ck(y===(erase?2:bit(...g.edges[q])),"reply");
        seen.add(q);state.b-=2;cost+=2;ck(state.b>=0,"overspend");state.p=1-state.p;
        tot.attempts++;tot.paid+=2;tot.erasures+=+erase;tot.bank_changes++;
        if(ai===ARMS.indexOf("target_union")&&y!==2){
          // Off-policy unrelated sign assignment on the same graph; preserves consistency of shifted equations.
          let [u,v]=g.edges[q],ySwap=y^(((0x2a6b5>>>u)^(0x2a6b5>>>v))&1);
          let [mass,post]=condition(g,state.swap,q,ySwap);ck(mass>EPS,"swapped posterior");state.swap=post
        }
      }
      ck(state.p===pAfter&&[0,1,2].includes(a),"action/bank");
      let y=bit(...g.cat[r.goals[state.p]]),actual=a===0?5:a===y+1?0:10;
      if(ai===ARMS.indexOf("target_union")){
        tot.masked_charge_cost+=cost+10*y;tot.masked_charge_decisions++;
        let sw=prob(state.swap,g.cat[r.goals[state.p]])>.5+EPS?1:0;tot.history_swap_cost+=cost+10*(sw!==y);
        if(f===2)state.swap=hazard(g,state.swap)
      }
      state.p=(state.p+r.shift)%2;ck(state.p===next&&state.b===b&&actual===loss,"score/transition");
      if(ai!==ARMS.indexOf("reset_truth"))ck(!state.flag||flag===1,"contradiction revival");
      state.flag=!!flag;state.t++;tot.decisions++;tot.regret+=loss;tot.wrong+=+(loss>0);tot.coverage+=+(a!==0)
    }return tot
  }
  function smallExact(){
    let edges=[[0,1],[1,2],[2,3],[3,4],[0,4],[1,4]],g={edges,cat:[[0,2],[1,3],[0,3],[2,4]],rows:[{goals:[0,1],shift:1},{goals:[2,3],shift:0},{goals:[1,2],shift:1},{goals:[3,0],shift:0}]};
    let cache=new Map();
    function risk(mask,t,p){let eq=[];for(let q=0;q<6;q++)if(mask>>q&1)eq.push([q,0]);let d=makeDSU(edges,eq),[a,b]=g.cat[g.rows[t].goals[p]];return d.root[a]===d.root[b]?0:5}
    function V(t,p,b,n,last,mask){
      if(t===4)return 0;let key=[t,p,b,n,last,mask].join(",");if(cache.has(key))return cache.get(key);
      let z=risk(mask,t,p)+V(t+1,p^g.rows[t].shift,b,0,-1,mask);
      if(b>=2&&n<2)for(let q=0;q<6;q++){let er=last===q?0:.25,pp=p^1;z=Math.min(z,2+er*V(t,pp,b-2,n+1,q,mask)+(1-er)*V(t,pp,b-2,n+1,q,mask|(1<<q)))}
      cache.set(key,z);return z
    }
    // Independent explicit recursive enumeration of all terminal/query branches at horizon one.
    function brute(mask,p,b,n,last){
      let adjacency=Array.from({length:5},()=>[]);for(let q=0;q<6;q++)if(mask>>q&1){let [a,b]=edges[q];adjacency[a].push(b);adjacency[b].push(a)}
      let [u,v]=g.cat[g.rows[3].goals[p]],todo=[u],seen=new Set([u]);while(todo.length){let a=todo.pop();for(let z of adjacency[a])if(!seen.has(z)){seen.add(z);todo.push(z)}}
      let z=seen.has(v)?0:5;if(n<2&&b>=2)for(let q=0;q<6;q++){let er=last===q?0:1/4;z=Math.min(z,2+er*brute(mask,1-p,b-2,n+1,q)+(1-er)*brute(mask|(1<<q),1-p,b-2,n+1,q))}return z
    }
    let checks=0;for(let mask=0;mask<64;mask++)for(let p=0;p<2;p++)for(let b of [0,2,4]){ck(Math.abs(V(3,p,b,0,-1,mask)-brute(mask,p,b,0,-1))<EPS,"small exact check");checks++}
    return {value_normalized:V(0,0,4,0,-1,0)/40,states:cache.size,independent_one_tick_checks:checks,scope:"stable five-node exact Bellman panel; one-tick independent enumeration"}
  }
  function lower(g){
    let counts=new Map();for(let r of g.rows){for(let k of new Set(r.goals))counts.set(k,(counts.get(k)??0)+1)}
    let max=Math.min(H,[...counts.values()].sort((a,b)=>b-a).slice(0,10).reduce((s,x)=>s+x,0));
    return .5*(1-max/H)
  }
  function intervals(blocks,ci,controls){
    let labels=[],ds=[],mu=[],se=[];
    for(let f=0;f<3;f++)for(let a of controls)for(let m=0;m<3;m++){
      let d=Array.from({length:16},(_,j)=>(m===2?-1:1)*(blocks[f][a][j][m]-blocks[f][ci][j][m]));let x=avg(d);
      labels.push([f,a,m]);ds.push(d);mu.push(x);se.push(Math.sqrt(d.reduce((s,v)=>s+(v-x)**2,0)/(15*16)))
    }
    let R=rng(44017),mx=[];
    for(let k=0;k<2500;k++){let idx=Array.from({length:3},()=>Array.from({length:16},()=>Math.floor(R()*16))),v=0;for(let q=0;q<labels.length;q++)if(se[q]>EPS)v=Math.max(v,Math.abs(avg(idx[labels[q][0]].map(i=>ds[q][i]))-mu[q])/se[q]);mx.push(v)}
    mx.sort((a,b)=>a-b);let critical=mx[Math.ceil(.95*mx.length)-1],groups={};
    for(let i=0;i<labels.length;i++){let [f,a,m]=labels[i],key=F[f]+":"+ARMS[a];(groups[key]??={family:F[f],control:ARMS[a],metrics:[]}).metrics.push({metric:["cost","quality","coverage"][m],benefit:mu[i],lower:mu[i]-critical*se[i],upper:mu[i]+critical*se[i]})}
    let entries=Object.values(groups);for(let e of entries)e.clears=e.metrics.every((m,i)=>m.lower>[.05,-.01,-.01][i]);return {critical,entries,cleared:entries.filter(e=>e.clears).length,total:entries.length}
  }
  let summary={status:"PUBLIC_DEVELOPMENT_ONLY",small_exact:smallExact(),arm_names:ARMS,family:{},scope:"Shared exact posterior inference; approximate path forecast, cap 256 candidate and 512 beam; not full compute certification or D1"},raw={},blocks=[];
  for(let f=0;f<3;f++){
    let rec=[],stats=Array.from({length:ARMS.length},()=>({evals:0,exclusions:0,paths:0})),b=Array.from({length:ARMS.length},()=>Array.from({length:16},()=>[0,0,0])),floors=[];
    for(let c=0;c<4;c++)for(let j=0;j<16;j++){
      let g=gen(f,c,j),ps=paths(g);floors.push(lower(g));
      let shared=null;
      for(let a=0;a<ARMS.length;a++){
        let r;if(a===1||a===2)r={...shared,rows:shared.rows.map(z=>{let r=[...z];r[2]=a;return r})};else r=run(f,c,j,a,g,ps);
        if(a===0)shared=r;
        stats[a].evals+=r.evals;stats[a].exclusions+=r.exclusions;stats[a].paths+=r.pathsSeen;
        for(let z of r.rows){b[a][j][0]+=(z[6].length*2+z[11])/(10*4*H);b[a][j][1]+=+(z[11]>0)/(4*H);b[a][j][2]+=+(z[7]!==0)/(4*H)}
        rec.push(...r.rows)
      }
    }
    let aud=replay(f,rec),st={};
    for(let a=0;a<ARMS.length;a++)st[ARMS[a]]={normalized:avg(b[a].map(z=>z[0])),wrong:avg(b[a].map(z=>z[1])),coverage:avg(b[a].map(z=>z[2])),proposal_evaluations:stats[a].evals,raw_path_seeds_seen:stats[a].paths,full_prefix_truth_exclusions:stats[a].exclusions};
    let strong=["joint","path_greedy","beam"].sort((a,b)=>st[a].normalized-st[b].normalized)[0];
    summary.family[F[f]]={stats:st,strongest_tested:strong,oracle_floor:0,relaxed_expected_loss_floor:avg(floors),oracle_headroom:st[strong].normalized,replay:aud,matched_charge_masked_normalized:aud.masked_charge_cost/(10*aud.masked_charge_decisions),off_policy_history_swap_normalized:aud.history_swap_cost/(10*aud.masked_charge_decisions)};
    raw[F[f]]=rec;blocks.push(b)
  }
  summary.comparisons=intervals(blocks,7,[0,1,2,3,4,5,6,8]);
  summary.verdict="PUBLIC_SCREEN_ONLY";return {summary,raw}
}
if(require.main===module){const fs=require("node:fs"),path=require("node:path"),out=process.argv[2];if(!out)throw Error("usage: node network_pilot.js NEW_OUTPUT_DIR");fs.mkdirSync(out,{recursive:false});const r=networkPilot();fs.writeFileSync(path.join(out,"network_summary.json"),JSON.stringify(r.summary,null,2)+"\n");for(const [name,rows] of Object.entries(r.raw))for(let c=0;c<4;c++)fs.writeFileSync(path.join(out,"network_"+name+"_"+c+".json"),JSON.stringify(rows.filter(z=>z[0]===c))+"\n");console.log(JSON.stringify(r.summary,null,2));}
module.exports=networkPilot;
