"use strict";
function timingBoundPilot(existing){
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

  // Independent GF(2) elimination, not the planner's parity union-find.
  function reduce(bs,mask,y=0){
    for(let [v,b] of bs){let p=31-Math.clz32(v);if(mask&(1<<p)){mask^=v;y^=b}}
    return [mask,y]
  }
  function insert(bs,mask,y){
    let [r,b]=reduce(bs,mask,y);if(!r)return b?null:bs;
    return [...bs,[r,b]].sort((a,b)=>b[0]-a[0])
  }
  const pm=([u,v])=>(1<<u)|(1<<v);
  function pred(cs,pair){
    let z=0;for(let c of cs){let [r,b]=reduce(c.bs,pm(pair));z+=c.w*(r?.5:b)}return z
  }
  function update(cs,pair,y){
    let next=[],mass=0;
    for(let c of cs){let [r,b]=reduce(c.bs,pm(pair));if(!r&&b!==y)continue;let w=c.w*(r?.5:1);mass+=w;let bs=insert(c.bs,pm(pair),y);ck(bs!==null,"independent inconsistent update");next.push({bs,w})}
    ck(mass>EPS,"zero posterior mass");for(let c of next)c.w/=mass;return next
  }
  function transition(cs){
    let out=new Map();for(let c of [...cs.map(x=>({bs:x.bs,w:x.w*11/12})),{bs:[],w:1/12}]){
      let k=c.bs.map(x=>x.join(":")).join(",");if(out.has(k))out.get(k).w+=c.w;else out.set(k,{...c})
    }return [...out.values()]
  }
  function inferenceCheck(){
    let checks=0,maxErr=0;
    const pairs=[[0,1],[1,2],[2,3],[0,3],[0,2],[1,3]];
    const label=(w,[u,v])=>((w>>u)^(w>>v))&1;
    for(let f of [0,2])for(let a=0;a<6;a++)for(let b=0;b<6;b++)for(let y of [0,1])for(let z of [0,1]){
      let cs=[{bs:[],w:1}],v=Array(16).fill(1/16);
      function obs(q,r){
        v=v.map((p,w)=>label(w,q)===r?p:0);let s=v.reduce((s,x)=>s+x,0);
        if(!s)return false;v=v.map(x=>x/s);cs=update(cs,q,r);return true
      }
      ck(obs(pairs[a],y),"first observation");
      if(f===2){v=v.map(p=>p*11/12+1/(12*16));cs=transition(cs)}
      if(!obs(pairs[b],z))continue;
      for(let q of pairs){
        let expected=v.reduce((s,p,w)=>s+p*label(w,q),0),err=Math.abs(pred(cs,q)-expected);
        ck(err<1e-10,"posterior enumeration");maxErr=Math.max(maxErr,err);checks++
      }
    }return {comparisons:checks,max_error:maxErr,scope:"explicit 16-law posterior with/without independent replacement"}
  }
  // All forests of rank <= 4, with incremental connected-demand masks.
  // No private law, sensor or erasure value is read in this function.
  function masks(g){
    let L=g.cat.length,md=new Uint8Array(1<<L).fill(255),par=Int8Array.from({length:N},(_,i)=>i),size=new Int8Array(N).fill(1),members=Int32Array.from({length:N},(_,i)=>1<<i);
    let demand=new Int32Array(N*N);
    for(let i=0;i<L;i++){let [u,v]=g.cat[i];demand[u*N+v]|=1<<i;demand[v*N+u]|=1<<i}
    let byDepth=[0,0,0,0,0];
    function root(a){while(par[a]!==a)a=par[a];return a}
    function visit(start,depth,mask){
      byDepth[depth]++;if(depth<md[mask])md[mask]=depth;if(depth===4)return;
      for(let q=start;q<g.edges.length;q++){
        let [a,b]=g.edges[q];a=root(a);b=root(b);if(a===b)continue; // cycles add no pair connectivity
        if(size[a]<size[b])[a,b]=[b,a];
        let m1=members[a],m2=members[b],next=mask;
        for(let aa=m1;aa;aa&=aa-1){let u=31-Math.clz32(aa&-aa);for(let bb=m2;bb;bb&=bb-1){let v=31-Math.clz32(bb&-bb);next|=demand[u*N+v]}}
        par[b]=a;size[a]+=size[b];members[a]=m1|m2;
        visit(q+1,depth+1,next);
        par[b]=b;size[a]-=size[b];members[a]=m1
      }
    }visit(0,0,0);
    return {md,byDepth}
  }
  function bankCover(g,mask){
    let dp=new Int16Array(10).fill(-100);dp[g.p]=0;
    for(let r of g.rows){
      let next=new Int16Array(10).fill(-100);
      for(let k=0;k<=4;k++)for(let p=0;p<2;p++)if(dp[2*k+p]>=0){
        for(let flip=0;flip<=1;flip++)if(k+flip<=4){
          let bank=p^flip,i=2*(k+flip)+(bank^r.shift),v=dp[2*k+p]+((mask>>>r.goals[bank])&1);
          next[i]=Math.max(next[i],v)
        }
      }dp=next
    }
    let out=[],v=0;for(let k=0;k<=4;k++){v=Math.max(v,dp[2*k],dp[2*k+1]);out.push(v)}return out
  }
  function coverageMatrix(g){
    let {md,byDepth}=masks(g),cov=Array.from({length:5},()=>Array(5).fill(0)),count=0;
    for(let m=0;m<md.length;m++)if(md[m]!==255){
      count++;let c=bankCover(g,m);for(let s=md[m];s<=4;s++)for(let k=0;k<=4;k++)cov[s][k]=Math.max(cov[s][k],c[k])
    }
    return {cov,byDepth,maskCount:count}
  }
  function bound(g){
    let {cov,byDepth,maskCount}=coverageMatrix(g),h=g.rows.length;
    let stop=(k,s)=>(2*k+5*(h-cov[s][k]))/(10*h);
    let perfect=Math.min(...Array.from({length:5},(_,k)=>stop(k,k))),memo=new Map();
    function V(k,s,flag){
      let key=[k,s,+flag].join(",");if(memo.has(key))return memo.get(key);
      let v=stop(k,s);
      if(k<4){
        // Every actual conditional attempt channel is included or improved:
        // fresh new-edge contact, repeat after failure, and no-new-edge
        // contact with either next flag (an extra optimistic freedom).
        v=Math.min(v,.75*V(k+1,s+1,false)+.25*V(k+1,s,true),
          V(k+1,s,false),V(k+1,s,true));
        if(flag)v=Math.min(v,V(k+1,s+1,false))
      }
      memo.set(key,v);return v
    }
    let relaxed=V(0,0,false);
    ck(perfect<=relaxed+EPS&&relaxed<=.5+EPS,"relaxation ordering");
    return {perfect,relaxed,cov,byDepth,maskCount}
  }
  function boundCheck(){
    let g={p:1,edges:[[0,1],[1,2],[2,3],[3,4],[0,4],[1,4]],cat:[[0,2],[1,3],[0,3],[2,4]],rows:[{goals:[0,1],shift:1},{goals:[2,3],shift:0},{goals:[1,2],shift:1},{goals:[3,0],shift:0}]};
    let independent=Array.from({length:5},()=>Array(5).fill(0)),checks=0;
    for(let set=0;set<1<<g.edges.length;set++){
      let es=g.edges.filter((_,i)=>set>>i&1),s=es.length;if(s>4)continue;
      let adj=Array.from({length:5},()=>[]);for(let [a,b] of es){adj[a].push(b);adj[b].push(a)}
      let connected=g.cat.map(([u,v])=>{let seen=new Set([u]),q=[u];while(q.length){for(let x of adj[q.pop()])if(!seen.has(x)){seen.add(x);q.push(x)}}return seen.has(v)});
      for(let flips=0;flips<16;flips++){
        let p=g.p,k=0,covered=0;
        for(let t=0;t<4;t++){let f=flips>>t&1;k+=f;p^=f;covered+=+connected[g.rows[t].goals[p]];p^=g.rows[t].shift}
        for(let a=s;a<=4;a++)for(let b=k;b<=4;b++)independent[a][b]=Math.max(independent[a][b],covered);
        checks++
      }
    }
    let x=coverageMatrix(g);ck(JSON.stringify(x.cov)===JSON.stringify(independent),"independent bank/forest enumeration");
    return {subsets_times_bank_tapes:checks,coverage:x.cov,scope:"5-node independent subset and all bank-flip tapes"}
  }

  // Optimistic mask Bellman: every legal edge success can be simulated by
  // choosing its resulting demand mask, and this relaxation can choose more.
  function timingBound(g,f){
    let {md,byDepth}=masks(g),available=[];
    for(let m=0;m<md.length;m++)if(md[m]!==255)available.push(m);
    let H0=g.rows.length,successors=new Map(),memo=new Map(),tailMemo=new Map(),bestMemo=new Map(),transitionChecks=0;
    function succ(s,m){
      let key=s*65536+m;if(successors.has(key))return successors.get(key);
      let r=available.filter(z=>md[z]<=s+1&&(z&m)===m);
      ck(r.length>0,"nonempty superset");successors.set(key,r);return r
    }
    function tail(t,p,m){
      let key=(t*2+p)*65536+m;if(tailMemo.has(key))return tailMemo.get(key);
      let v=0,live=1,bank=p;
      for(let u=t;u<H0;u++){
        v+=5*(1-live*((m>>>g.rows[u].goals[bank])&1));
        if(f===2)live*=11/12;bank^=g.rows[u].shift
      }
      tailMemo.set(key,v);return v
    }
    function key(t,p,k,s,m,n,flag){return (((((t*2+p)*5+k)*5+s)*3+n)*2+flag)*65536+m}
    function V(t,p,k,s,m,n,flag){
      if(t===H0)return 0;
      if(k===4)return tail(t,p,m);
      if(n===2)flag=0;
      let kk=key(t,p,k,s,m,n,flag);if(memo.has(kk))return memo.get(kk);
      let r=g.rows[t],pnext=p^r.shift,risk=((m>>>r.goals[p])&1)?0:5;
      let continuation=V(t+1,pnext,k,s,m,0,0);
      if(f===2)continuation=continuation*11/12+V(t+1,pnext,k,0,0,0,0)/12;
      let value=risk+continuation;
      if(n<2){
        let pp=p^1,nn=n+1,k2=k+1,kk2=key(t,pp,k2,s,m,nn,0);
        let win;
        if(bestMemo.has(kk2))win=bestMemo.get(kk2);
        else{
          win=Infinity;for(let z of succ(s,m)){transitionChecks++;win=Math.min(win,V(t,pp,k2,s+1,z,nn,0))}
          bestMemo.set(kk2,win)
        }
        let fail=V(t,pp,k2,s,m,nn,1),noNew=V(t,pp,k2,s,m,nn,0);
        value=Math.min(value,2+.75*win+.25*fail,2+noNew,2+fail);
        if(flag)value=Math.min(value,2+win)
      }
      memo.set(kk,value);return value
    }
    let floor=V(0,g.p,0,0,0,0,0)/(10*H0);
    return {floor,states:memo.size,tail_states:tailMemo.size,successor_queries:bestMemo.size,transition_checks:transitionChecks,attainable_masks:available.length,forest_counts:byDepth}
  }
  // Separate exact small solver: actual edge sets, not demand-mask supersets.
  // Switch law is announced in this reference to isolate mask relaxation.
  function exactSmall(g,f){
    const H0=g.rows.length,E=g.edges.length,mc=new Map(),riskCache=new Map();
    function risk(t,p,mask){
      let key=(t*2+p)*(1<<E)+mask;if(riskCache.has(key))return riskCache.get(key);
      let [u,v]=g.cat[g.rows[t].goals[p]],adj=Array.from({length:5},()=>[]);
      for(let q=0;q<E;q++)if(mask>>q&1){let [a,b]=g.edges[q];adj[a].push(b);adj[b].push(a)}
      let seen=new Set([u]),Q=[u];while(Q.length)for(let w of adj[Q.pop()])if(!seen.has(w)){seen.add(w);Q.push(w)}
      let r=seen.has(v)?0:5;riskCache.set(key,r);return r
    }
    function V(t,p,k,n,last,mask){
      if(t===H0)return 0;
      let key=[t,p,k,n,last,mask].join(":");if(mc.has(key))return mc.get(key);
      let pp=p^g.rows[t].shift,v=V(t+1,pp,k,0,-1,mask);
      if(f===2)v=11*v/12+V(t+1,pp,k,0,-1,0)/12;
      v+=risk(t,p,mask);
      if(k<4&&n<2)for(let q=0;q<E;q++){
        let er=last===q?0:.25;
        v=Math.min(v,2+er*V(t,p^1,k+1,n+1,q,mask)+(1-er)*V(t,p^1,k+1,n+1,q,mask|(1<<q)))
      }
      mc.set(key,v);return v
    }
    return {exact:V(0,g.p,0,0,-1,0)/(10*H0),states:mc.size}
  }
  function checkTiming(){
    const edges=[[0,1],[1,2],[2,3],[3,4],[0,4],[1,4]],cat=[[0,2],[1,3],[0,3],[2,4],[0,4]];
    let n=0,rows=[],maxGap=0;
    for(let j=0;j<12;j++){
      let R=rng(18239+j*197),g={edges,cat,p:Math.floor(R()*2),rows:Array.from({length:4},()=>({goals:[Math.floor(R()*cat.length),Math.floor(R()*cat.length)],shift:Math.floor(R()*2)}))};
      for(let f of [0,2]){
        let rel=timingBound(g,f),ex=exactSmall(g,f),old=bound(g);
        ck(rel.floor<=ex.exact+1e-10,"mask relaxation exceeds exact");
        ck(rel.floor+1e-10>=old.relaxed,"timing bound weaker than previous relaxation");
        rows.push({layout:j,family:f,old:old.relaxed,timed:rel.floor,exact:ex.exact,states:ex.states});
        maxGap=Math.max(maxGap,ex.exact-rel.floor);n++
      }
    }return {cases:n,max_exact_minus_relaxed:maxGap,panels:rows,scope:"Actual-edge exact Bellman, stable and announced independent law replacement"}
  }
  function intervals(values){
    let keys=Object.keys(values),means=keys.map(k=>avg(values[k])),se=keys.map((k,i)=>Math.sqrt(values[k].reduce((s,v)=>s+(v-means[i])**2,0)/(15*16))),R=rng(44017),mx=[];
    for(let z=0;z<2500;z++){
      let samples=Array.from({length:3},()=>Array.from({length:16},()=>Math.floor(R()*16))),v=0;
      for(let i=0;i<keys.length;i++)if(se[i]>EPS){let f=F.indexOf(keys[i].split(":")[0]);v=Math.max(v,Math.abs(avg(samples[f].map(j=>values[keys[i]][j]))-means[i])/se[i])}
      mx.push(v)
    }mx.sort((a,b)=>a-b);let critical=mx[Math.ceil(.95*mx.length)-1],out={};
    keys.forEach((k,i)=>out[k]={mean:means[i],lower:means[i]-critical*se[i],upper:means[i]+critical*se[i]});return {critical,coordinates:out}
  }
  let summary={status:"PUBLIC_TIMING_BOUND_ONLY",small_check:checkTiming(),family:{},scope:"Optimistic finite mask Bellman; conditional expected cost; no new holdout; model-scoped, not realized-sample ceiling"},raw=[],values={};
  ck(existing.length===192,"old layout count");
  for(let f=0;f<3;f++){
    let panels=[];
    for(let c=0;c<4;c++)for(let j=0;j<16;j++){
      let old=existing.find(x=>x.family===F[f]&&x.cell===c&&x.layout===j);ck(old,"old layout row");
      let g=gen(f,c,j),z=timingBound(g,f);ck(z.floor+1e-10>=old.relaxed,"public lower bound ordering");
      panels.push({family:F[f],cell:c,layout:j,old_floor:old.relaxed,timed_floor:z.floor,beam_conditional:old.beam.conditional,opt_conditional:old.opt.conditional,states:z.states,tail_states:z.tail_states,successor_queries:z.successor_queries,transition_checks:z.transition_checks,attainable_masks:z.attainable_masks,forest_counts:z.forest_counts})
    }
    let cluster=fn=>Array.from({length:16},(_,j)=>avg(panels.filter(r=>r.layout===j).map(fn)));
    values[F[f]+":beam_headroom"]=cluster(r=>r.beam_conditional-r.timed_floor);
    values[F[f]+":opt_headroom"]=cluster(r=>r.opt_conditional-r.timed_floor);
    summary.family[F[f]]={layouts:panels.length,old_floor:avg(panels.map(r=>r.old_floor)),timed_floor:avg(panels.map(r=>r.timed_floor)),beam_conditional:avg(panels.map(r=>r.beam_conditional)),opt_conditional:avg(panels.map(r=>r.opt_conditional)),bellman_states:panels.reduce((s,r)=>s+r.states,0),tail_states:panels.reduce((s,r)=>s+r.tail_states,0),transition_checks:panels.reduce((s,r)=>s+r.transition_checks,0)};
    raw.push(...panels)
  }
  summary.intervals=intervals(values);
  summary.verdict=F.some(f=>summary.intervals.coordinates[f+":beam_headroom"].upper<=.05)?"PUBLIC_EXPECTED_HEADROOM_UPPER_AT_OR_BELOW_MARGIN":"NO_TIGHT_NO_GO_ESTABLISHED";
  return {summary,raw}
}

if(require.main===module){
 const fs=require("node:fs"),path=require("node:path"),out=process.argv[2],input=process.argv[3]||path.join(__dirname,"network_headroom_layouts.json");
 if(!out)throw Error("usage: node timing_bound.js NEW_OUTPUT_DIR [HEADROOM_LAYOUTS_JSON]");
 const r=timingBoundPilot(JSON.parse(fs.readFileSync(input,"utf8")));fs.mkdirSync(out,{recursive:false});
 fs.writeFileSync(path.join(out,"timing_bound_summary.json"),JSON.stringify(r.summary,null,2)+"\n");
 fs.writeFileSync(path.join(out,"timing_bound_layouts.json"),JSON.stringify(r.raw,null,2)+"\n");console.log(JSON.stringify(r.summary,null,2))
}
module.exports=timingBoundPilot;
