"use strict";
function publicPilot(){
  const F=["persistent","transfer","switch"], M=["fresh","stale","conflict","missing"];
  const ARMS=["joint","single0","single2","independent","passive","always","history_myopic","history_minimax","no_probe_bayes"];
  const H=4,B=8, prices=[3,2], eps=1e-12;
  const assert=(x,m)=>{if(!x)throw Error(m)};
  const mean=a=>a.reduce((s,x)=>s+x,0)/a.length;
  const init=[.5,0,0,.5];
  function mode(c,t){return M[(c+t)%4]}
  function context(f,i,t){return (i%2)^((f===0)?0:(t%2))}
  const right=(w,x,p)=>1+((w%2)^x^p);
  function regret(w,x,p,a){return a===0?5:a===right(w,x,p)?0:10}
  function move(w,x,p,a){return regret(w,x,p,a)===0?p^1:p}
  function next(f,b){let r=[0,0,0,0],h=f===2?.25:0;for(let w=0;w<4;w++){let v=w%2;r[2*v+v]+=b[w]*(1-h);r[2*v+1-v]+=b[w]*h}return r}
  function eventList(m,model){
    if(m==="missing")return [[null,null,null]];
    let z=[];for(let g=0;g<2;g++)for(let h=0;h<2;h++){
      if(model==="single0"){if(h===0)z.push([g,null,null]);continue}
      if(model==="single2"){if(g===0)z.push([null,null,h]);continue}
      if(model==="independent"){for(let j=0;j<2;j++)z.push([g,j,h]);continue}
      z.push([g,m==="conflict"?1-g:g,h])
    }return z
  }
  function observeModel(o,model){return model==="single0"?[o[0],null,null]:model==="single2"?[null,null,o[2]]:o}
  function likelihood(w,m,o,model){
    if(m==="missing")return 1;
    let old=w>>1,now=w%2,g=m==="stale"?old:now;
    const p=(a,b,s)=>a===null?1:a===b?s:1-s;
    let r=m==="conflict"?(o[0]===null?1:.5):p(o[0],g,.75);
    if(model==="independent")r*=m==="conflict"?(o[1]===null?1:.5):p(o[1],g,.75);
    else if(model==="joint"&&o[0]!==null&&o[1]!==(m==="conflict"?1-o[0]:o[0]))return 0;
    return r*p(o[2],now,2/3)
  }
  function update(b,l){let r=b.map((v,w)=>v*l(w)),s=r.reduce((x,y)=>x+y,0);return [s,s>eps?r.map(v=>v/s):null]}
  const keyBel=b=>b.map(v=>Math.round(v*1e11)).join(",");
  function planner(f,c,i,arm){
    const model=arm==="single0"||arm==="single2"||arm==="independent"?arm:"joint";
    const robust=["passive","always","history_minimax"].includes(arm);
    const noProbe=arm==="passive"||arm==="no_probe_bayes";
    const myopic=arm==="history_myopic"||robust;
    const cache=new Map(),preCache=new Map();
    function before(t,p,b,bel){
      if(t===H)return 0;
      let k=[t,p,b,keyBel(bel)].join(":");if(preCache.has(k))return preCache.get(k);
      let sum=0,total=0;for(const o of eventList(mode(c,t),model)){
        const [prob,post]=update(bel,w=>likelihood(w,mode(c,t),o,model));
        if(prob>eps){sum+=prob*choose(t,p,b,post,0,0).v;total+=prob}
      }
      assert(Math.abs(total-1)<1e-8,"observation model not normalized "+model);
      preCache.set(k,sum);return sum
    }
    function choose(t,p,b,bel,n,mask){
      const k=[t,p,b,n,mask,keyBel(bel)].join(":");
      if(cache.has(k))return cache.get(k);
      let best={v:Infinity,type:"a",id:0};
      const consider=(v,type,id)=>{if(v<best.v-eps)best={v,type,id}};
      const x=context(f,i,t), support=bel.map((v,w)=>v>eps?w:-1).filter(w=>w>=0);
      let force=arm==="always"&&n===0&&prices.some(v=>v<=b);
      if(!force)for(let a=0;a<3;a++){
        let v=robust?Math.max(...support.map(w=>regret(w,x,p,a))):bel.reduce((s,q,w)=>s+q*regret(w,x,p,a),0);
        if(!myopic&&t+1<H)for(let pp=0;pp<2;pp++){
          const [prob,post]=update(bel,w=>move(w,x,p,a)===pp?1:0);
          if(prob>eps)v+=prob*before(t+1,pp,b,next(f,post))
        }
        consider(v,"a",a)
      }
      if(!noProbe&&n<2)for(let q=0;q<2;q++)if(prices[q]<=b){
        let fail=(mask&(1<<q))?0:q===0?.25:.5,pp=p^(q===0?1:0),bb=b-prices[q],mm=mask|(1<<q);
        let vals=[],ex=0;
        if(fail>0){let v=choose(t,pp,bb,bel,n+1,mm).v;vals.push(v);ex+=fail*v}
        for(let bit=0;bit<2;bit++){
          const [prob,post]=update(bel,w=>w%2===bit?1:0);
          if(prob>eps){let v=choose(t,pp,bb,post,n+1,mm).v;vals.push(v);ex+=(1-fail)*prob*v}
        }
        consider(prices[q]+(robust?Math.max(...vals):ex),"q",q)
      }
      assert(Number.isFinite(best.v),"no legal action");cache.set(k,best);return best
    }
    return {model,choose,before,states:()=>cache.size+preCache.size}
  }
  function rng(seed){let x=seed>>>0;return ()=>{x=(Math.imul(x,1664525)+1013904223)>>>0;return x/4294967296}}
  function tape(f,c,j){
    let seed=(0x9e3779b9^Math.imul(f+1,0x85ebca6b)^Math.imul(c+1,0xc2b2ae35)^Math.imul(j+1,0x27d4eb2d))>>>0;
    let r=rng(seed),w=r()<.5?0:1,old=w,rows=[];
    for(let t=0;t<H;t++){rows.push([old,w,r(),r(),r(),r()]);old=w;let flip=r();if(f===2&&flip<.25)w^=1}
    return {seed,rows}
  }
  function obsFrom(row,m){let [old,w,u,v]=row;if(m==="missing")return [null,null,null];let g=m==="conflict"?(u<.5?0:1):(u<.75?(m==="stale"?old:w):1-(m==="stale"?old:w));let h=v<2/3?w:1-w;return [g,m==="conflict"?1-g:g,h]}
  function run(f,c,j,arm,P){
    let {rows}=tape(f,c,j),p=(j>>1)%2,b=B,bel=init,records=[];
    for(let t=0;t<H;t++){
      const x=context(f,j,t),row=rows[t],w=row[1],start=p,o=obsFrom(row,mode(c,t)),om=observeModel(o,P.model);
      let post=update(bel,v=>likelihood(v,mode(c,t),om,P.model))[1];assert(post,"impossible observed likelihood");
      let n=0,mask=0,attempts=[],a;
      while(true){
        let d=P.choose(t,p,b,post,n,mask);
        if(d.type==="a"){a=d.id;break}
        const q=d.id;assert(n<2&&b>=prices[q],"illegal probe");
        let erased=!(mask&(1<<q))&&row[4+q]<(q===0?.25:.5),reply=erased?null:w;
        b-=prices[q];p^=q===0?1:0;n++;mask|=1<<q;attempts.push([q,reply]);
        if(reply!==null){post=update(post,v=>v%2===reply?1:0)[1];assert(post,"paid reply contradicts model")}
      }
      const loss=regret(w,x,p,a),end=move(w,x,p,a);
      records.push([c,j,arm,t,start,o,attempts,a,end,b,loss]);
      post=update(post,v=>move(v,x,p,a)===end?1:0)[1];assert(post,"movement contradicts model");bel=next(f,post);p=end
    }return records
  }
  // Separate accounting and generator replay: integer modular RNG, independently decoded transitions.
  function replay(f,records){
    let state=null,tot={decisions:0,attempts:0,erasures:0,paid:0,regret:0,wrong:0,coverage:0};
    for(const z of records){
      let [c,j,arm,t,start,o,attempts,a,end,b,loss]=z;
      if(t===0){
        let s=BigInt(tape(f,c,j).seed),q=()=>{s=(1664525n*s+1013904223n)%4294967296n;return Number(s)/4294967296};
        let law=+(q()>=.5),prior=law,seq=[];
        for(let k=0;k<4;k++){let u=q(),v=q(),e0=q(),e1=q(),flip=q();seq.push({law,prior,u,v,e:[e0,e1]});prior=law;if(f===2&&flip<.25)law=1-law}
        state={c,j,arm,p:Math.floor(j/2)%2,b:8,t:0,seq}
      }
      assert(state.c===c&&state.j===j&&state.arm===arm&&state.t===t&&state.p===start,"record order/start");
      const r=state.seq[t],m=M[(c+t)%4];let expected;
      if(m==="missing")expected=[null,null,null];
      else {let base=m==="stale"?r.prior:r.law;let bit=m==="conflict"?+(r.u>=.5):r.u>=.75?1-base:base;expected=[bit,m==="conflict"?1-bit:bit,r.v>=2/3?1-r.law:r.law]}
      assert(JSON.stringify(o)===JSON.stringify(expected),"observation");
      let seen=[false,false];assert(attempts.length<=2,"attempt cap");
      for(const [q,y] of attempts){
        assert(q===0||q===1,"legal query");let charge=q===0?3:2;
        let erasure=!seen[q]&&r.e[q]<(q===0?1/4:1/2);
        assert(y===(erasure?null:r.law),"reply");seen[q]=true;
        state.b-=charge;assert(state.b>=0,"overspend");if(q===0)state.p=1-state.p;
        tot.attempts++;tot.erasures+=+erasure;tot.paid+=charge
      }
      assert([0,1,2].includes(a),"action legality");
      let x=(j%2+(f===0?0:t%2))%2,good=1+((r.law+x+state.p)%2),actual=a===0?5:a===good?0:10;
      if(a===good)state.p=1-state.p;
      assert(actual===loss&&state.p===end&&state.b===b,"scoring/transition");
      state.t++;tot.decisions++;tot.regret+=actual;tot.wrong+=+(actual>0);tot.coverage+=+(a!==0)
    }return tot
  }
  function resetRegression(){
    function make(){return {support:3,segment:0,flag:false,ever:false,spend:0,remaining:8,seen:new Set()}}
    function packet(s,mask){s.support&=mask;if(!s.support){s.flag=true;s.ever=true}return s}
    function paid(s,id,price,reply){
      if(s.seen.has(id)||price>s.remaining)throw Error("invalid or duplicate receipt");
      s.seen.add(id);s.spend+=price;s.remaining-=price;
      if(reply!==null)packet(s,1<<reply)
    }
    function reset(s,trusted){if(!trusted)return; s.segment++;s.support=3;s.flag=false}
    const s=make();packet(s,1);packet(s,2);packet(s,2);assert(s.support===0&&s.flag&&s.ever,"no revival");
    paid(s,"e",2,null);assert(s.support===0&&s.spend===2,"erasure");
    reset(s,false);assert(s.flag&&s.support===0,"untrusted reset");
    reset(s,true);assert(s.support===3&&!s.flag&&s.ever&&s.spend===2,"trusted reset ledger");
    packet(s,1);paid(s,"c",2,1);assert(s.support===0&&s.flag&&s.spend===4,"contradictory paid reply");
    let duplicate=false;try{paid(s,"c",2,1)}catch{duplicate=true}assert(duplicate&&s.spend===4,"duplicate paid");
    let checked=0;for(let x=0;x<4;x++)for(let y=0;y<4;y++)for(let z=0;z<4;z++)for(let a of [null,0,1]){
      let u=make();packet(u,x);packet(u,y);paid(u,"p",2,a);packet(u,z);
      let want=x&y&z&(a===null?3:1<<a);
      assert(u.support===want&&u.flag===(want===0)&&u.spend===2,"prefix projection");checked++
    }
    // Reproduce the prior fallback bug abstractly: after contradiction, reset suffix to packet.
    let legacy=3;for(const cur of [1,2,2]){legacy&=cur;if(!legacy)legacy=cur}
    assert(legacy===2,"legacy counterexample");
    return {status:"PASS_PUBLIC_REGRESSION",exhaustive_prefix_cases:checked,legacy_suffix_revival:legacy,full_prefix_after_contradiction:0,spend_after_reset_and_contradictory_reply:s.spend,prior_violation_preserved:s.ever}
  }
  const summary={status:"PUBLIC_DEVELOPMENT_ONLY",seed_count_per_family_cell:64,horizon:H,regression:resetRegression(),families:{},scope:"finite action menu, known binary law class, exact joint Bayesian reference; not independent reoptimization or D1"};
  const raw={};
  for(let f=0;f<3;f++){
    let records=[],stats={},expected=[],solvers=new Map();
    for(let c=0;c<4;c++)for(let i=0;i<2;i++){
      for(const arm of ARMS)solvers.set([c,i,arm].join(":"),planner(f,c,i,arm));
      for(let p=0;p<2;p++)expected.push(solvers.get([c,i,"joint"].join(":")).before(0,p,B,init)/(10*H))
    }
    for(let c=0;c<4;c++)for(let j=0;j<64;j++)for(const a of ARMS)records.push(...run(f,c,j,a,solvers.get([c,j%2,a].join(":"))));
    let audit=replay(f,records);
    for(const a of ARMS){
      let ar=records.filter(z=>z[2]===a),n=ar.length,spend=ar.reduce((s,z)=>s+z[6].reduce((v,q)=>v+prices[q[0]],0),0),loss=ar.reduce((s,z)=>s+z[10],0);
      stats[a]={decisions:n,normalized:(spend+loss)/(10*n),regret:loss,paid:spend,wrong:mean(ar.map(z=>+(z[10]>0))),coverage:mean(ar.map(z=>+(z[7]!==0)))}
    }
    assert(audit.paid===Object.values(stats).reduce((s,v)=>s+v.paid,0)&&audit.regret===Object.values(stats).reduce((s,v)=>s+v.regret,0),"independent totals");
    let exact=mean(expected);
    summary.families[F[f]]={exact_joint_expected_normalized:exact,oracle_floor:0,expected_oracle_headroom:exact,empirical_oracle_headroom:stats.joint.normalized,headroom_exceeds_005:exact>.05,best_single:stats.single0.normalized<=stats.single2.normalized?"single0":"single2",stats,audit,exact_reference_cached_states:[...solvers.values()].reduce((s,v)=>s+v.states(),0)};
    raw[F[f]]=records;
  }
  summary.verdict=Object.values(summary.families).every(f=>f.headroom_exceeds_005)?"ORACLE_HEADROOM_ONLY_EXACT_REFERENCE_OPTIMAL_NO_POPULATION_SUPERIORITY":"CG1_HEADROOM_FAIL_IN_AT_LEAST_ONE_FAMILY";
  return {summary,raw};
}
if (require.main===module) {
 const fs=require("node:fs"),path=require("node:path"); const out=process.argv[2]; if(!out)throw Error("usage: node finite_pilot.js NEW_OUTPUT_DIRECTORY"); fs.mkdirSync(out,{recursive:false}); const r=publicPilot(); fs.writeFileSync(path.join(out,"finite_summary.json"),JSON.stringify(r.summary,null,2)+"\n"); for(const [name,rows] of Object.entries(r.raw))fs.writeFileSync(path.join(out,"finite_"+name+".json"),JSON.stringify(rows)+"\n"); console.log(JSON.stringify(r.summary,null,2));
}
module.exports=publicPilot;
