"use strict";
function compositionalPilot(){
  const F=["persistent","transfer","switch"], M=["fresh","stale","conflict","missing"];
  const ARMS=["joint","single0","single2","independent","passive","always","budget_aware","support","causal_value","no_probe"];
  const H=16,B=8,N=2048,PR=[2,3],EPS=1e-11;
  const check=(x,m)=>{if(!x)throw Error(m)};
  const mean=a=>a.reduce((s,x)=>s+x,0)/a.length;
  const prior=Float64Array.from({length:N},(_,i)=>.5/N+(i<32?.5/32:0));
  const par=n=>{let x=0;while(n){x^=1;n&=n-1}return x};
  const feat=x=>{let a=x&1,b=x>>1&1,c=x>>2&1,d=x>>3&1;return 1|(a<<1)|(b<<2)|(c<<3)|(d<<4)|((a&b)<<5)|((b&c)<<6)|((c&d)<<7)|((a&d)<<8)|((a&b&c)<<9)|((b&c&d)<<10)};
  const Y=Array.from({length:16},(_,x)=>Uint8Array.from({length:N},(_,w)=>par(feat(x)&w)));
  const patterns=Array.from({length:16},(_,x)=>Uint8Array.from({length:N},(_,w)=>Y[x][w]|(Y[x^1][w]<<1)|(Y[x^6][w]<<2)|(Y[x^7][w]<<3)));
  const bitMasks=Array.from({length:4},(_,j)=>Array.from({length:2},(_,b)=>{let mask=0;for(let k=0;k<16;k++)if((k>>j&1)===b)mask|=1<<k;return mask}));
  const full=65535;
  function rng(seed){let s=seed>>>0;return ()=>{s=(Math.imul(s,1664525)+1013904223)>>>0;return s/4294967296}}
  function seedFor(f,c,j){return (0x31b954ad^Math.imul(f+1,0x9e3779b1)^Math.imul(c+1,0x85ebca77)^Math.imul(j+1,0xc2b2ae3d))>>>0}
  function gen(f,c,j){
    let r=rng(seedFor(f,c,j)),sample=()=>{let a=r(),b=r();return Math.floor(b*(a<.5?32:N))},law=sample(),p=Math.floor(r()*2),initialG=Math.floor(r()*2),rows=[];
    for(let t=0;t<H;t++){
      let x=Math.floor(r()*(f===1?8:16))+(f===1&&t>=8?8:0);
      rows.push({x,law,g:r(),h:r(),e:[r(),r()]});
      let u=r(),nextLaw=sample();if(f===2&&u<.125)law=nextLaw;
    }
    return {p,initialG,rows}
  }
  function obs(row,m,p,last){
    if(m==="missing")return [null,null,null];
    const y=Y[row.x^p][row.law];
    const g=m==="stale"?last:m==="conflict"?+(row.g>=.5):row.g<.75?y:1-y;
    const h=row.h<2/3?y:1-y;return [g,m==="conflict"?1-g:g,h]
  }
  function normalize(b){let s=0;for(let w=0;w<N;w++)s+=b[w];if(s<=EPS)return false;for(let w=0;w<N;w++)b[w]/=s;return true}
  function observe(b,x,o,m,arm){
    if(m==="missing")return;
    const a=arm==="single0",d=arm==="single2",ind=arm==="independent",yy=Y[x];
    for(let w=0;w<N;w++){
      let y=yy[w],factor=1;
      if(m==="fresh"&&!d){factor*=o[0]===y?.75:.25;if(ind)factor*=o[1]===y?.75:.25}
      if(!a)factor*=o[2]===y?2/3:1/3;
      b[w]*=factor
    }
    check(normalize(b),"nonzero observed posterior")
  }
  function hardUpdate(b,x,y){let yy=Y[x];for(let w=0;w<N;w++)if(yy[w]!==y)b[w]=0;return normalize(b)}
  function mix(b){for(let w=0;w<N;w++)b[w]=.875*b[w]+.125*prior[w]}
  function forecast(xs,t){let r=[];for(let k=t+1;k<H;k++)r.push({x:xs[k],weight:Math.pow(.78,k-t)});return r}
  function solve(b,x,p,bal,arm,xs,t,f){
    let pat=patterns[x],mass=new Float64Array(16);
    let useTail=arm==="budget_aware"||arm==="causal_value";
    let forecastRows=useTail?forecast(xs,t):[];
    let sums=useTail?Array.from({length:16},()=>new Float64Array(16)):null;
    for(let w=0;w<N;w++)if(b[w]>EPS){
      let k=pat[w],v=b[w];mass[k]+=v;
      if(useTail)for(let u=0;u<16;u++)if(Y[u][w])sums[u][k]+=v
    }
    let mask=0;for(let k=0;k<16;k++)if(mass[k]>EPS)mask|=1<<k;
    const totalMemo=new Map(),riskMemo=new Map(),tailMemo=new Map(),chooseMemo=new Map();
    function total(s){if(totalMemo.has(s))return totalMemo.get(s);let z=0;for(let k=0;k<16;k++)if(s>>k&1)z+=mass[k];totalMemo.set(s,z);return z}
    function risk(s,u){let key=s*16+u;if(riskMemo.has(key))return riskMemo.get(key);let z=0;for(let k=0;k<16;k++)if(s>>k&1)z+=sums[u][k];let v=z/total(s);riskMemo.set(key,v);return v}
    function tail(s,budget){
      if(!useTail||!forecastRows.length)return 0;
      if(arm==="budget_aware")s=mask; // matched budget forecast, not conditional information value
      let key=s*9+budget;if(tailMemo.has(key))return tailMemo.get(key);
      let dp=new Float64Array(budget+1);
      for(let k=forecastRows.length-1;k>=0;k--){
        const {x:u,weight}=forecastRows[k];
        const haz=f===2?Math.pow(.875,k+1):1;
        // Conditional law replacement prior has equal label mass because bias is uniform.
        let p0=.5+haz*(risk(s,u)-.5),p1=.5+haz*(risk(s,u^1)-.5);
        let r=5*(Math.min(p0,1-p0)+Math.min(p1,1-p1)); // average risk, 10 loss units
        let v=new Float64Array(budget+1);
        for(let bb=0;bb<=budget;bb++)v[bb]=Math.min(weight*r+dp[bb],bb>=2?weight*(2+.25*r)+dp[bb-2]:Infinity);
        dp=v
      }
      let v=dp[budget];tailMemo.set(key,v);return v
    }
    const robust=arm==="passive"||arm==="always";
    const noProbe=arm==="passive"||arm==="no_probe";
    function decide(s,p,budget,n,seen){
      let key=[s,p,budget,n,seen].join(":");if(chooseMemo.has(key))return chooseMemo.get(key);
      let best={v:Infinity,type:"a",id:1};
      const consider=(v,type,id)=>{if(v<best.v-EPS)best={v,type,id}};
      let den=total(s),parts=[s&bitMasks[p][0],s&bitMasks[p][1]],pr=parts.map(z=>total(z)/den);
      const force=arm==="always"&&n===0&&budget>=2;
      if(!force)for(const a of [1,2,0]){
        let v=a===0?5:robust?(pr[2-a]>EPS?10:0):10*pr[2-a];
        if(useTail){
          if(a===0)v+=tail(s,budget);
          else for(let j=0;j<2;j++)if(pr[j]>EPS)v+=pr[j]*tail(parts[j],budget)
        }
        consider(v,"a",a)
      }
      if(!noProbe&&n<2)for(let q=0;q<2;q++)if(PR[q]<=budget){
        let after=p^(q===1?1:0),idx=q===0?p:2+p,fail=(seen&(1<<q))?0:.25;
        let values=[],ev=0;
        if(fail>0){let v=decide(s,after,budget-PR[q],n+1,seen|1<<q).v;values.push(v);ev+=fail*v}
        for(let y=0;y<2;y++){
          let sub=s&bitMasks[idx][y],prob=total(sub)/den;
          if(prob>EPS){let v=decide(sub,after,budget-PR[q],n+1,seen|1<<q).v;values.push(v);ev+=(1-fail)*prob*v}
        }
        consider(PR[q]+(robust?Math.max(...values):ev),"q",q)
      }
      check(Number.isFinite(best.v),"legal decision");
      chooseMemo.set(key,best);return best
    }
    return {decide,mask,states:()=>chooseMemo.size,patternCount:()=>mask.toString(2).split("1").length-1}
  }
  function run(f,c,j,ai){
    const arm=ARMS[ai],g=gen(f,c,j),xs=g.rows.map(r=>r.x);
    let p=g.p,budget=B,last=g.initialG,b=Float64Array.from(prior),segment=new Uint8Array(N).fill(1),violated=false,contradictions=0,states=0,rows=[],nonlinear=0;
    function trusted(x,y){
      if(arm==="support"){
        let any=0,yy=Y[x];for(let w=0;w<N;w++){segment[w]&=+(yy[w]===y);any+=segment[w]}
        if(!any&&!violated){violated=true;contradictions++}
        if(!hardUpdate(b,x,y)){
          // Statistical local fallback only; the persistent segment stays empty.
          b=Float64Array.from(prior);check(hardUpdate(b,x,y),"fallback")
        }
      }else check(hardUpdate(b,x,y),"Bayesian support")
    }
    for(let t=0;t<H;t++){
      let r=g.rows[t],start=p,before=budget,m=M[(c+t)%4],o=obs(r,m,p,last);
      if(o[0]!==null)last=o[0];
      if(r.law>=32)nonlinear++;
      observe(b,r.x^p,o,m,arm);
      let plan=solve(b,r.x,p,budget,arm,xs,t,f),s=plan.mask,seen=0,n=0,attempts=[],a;
      while(true){
        let d=plan.decide(s,p,budget,n,seen);
        if(d.type==="a"){a=d.id;break}
        let q=d.id,ctx=(r.x^p)^(q===1?6:0),idx=q===0?p:2+p;
        check(n<2&&budget>=PR[q],"attempt legality");
        let erase=!(seen&(1<<q))&&r.e[q]<.25,reply=erase?null:Y[ctx][r.law];
        budget-=PR[q];seen|=1<<q;n++;
        if(q===1)p^=1;
        if(reply!==null){s&=bitMasks[idx][reply];trusted(ctx,reply);check(s>0,"planning reply support")}
        attempts.push([q,reply])
      }
      states+=plan.states();
      let y=Y[r.x^p][r.law],loss=a===0?5:a===1+y?0:10;
      if(a!==0)trusted(r.x^p,y);
      if(loss===0)p^=1;
      let obsCode=o.reduce((z,v,k)=>z+(v===null?2:v)*Math.pow(3,k),0);
      let codes=attempts.map(([q,r])=>q*3+(r===null?2:r));
      rows.push([c,j,ai,t,start,obsCode,codes,a,p,budget,loss,+violated]);
      check(before-budget===attempts.reduce((z,[q])=>z+PR[q],0),"charges");
      if(f===2&&arm!=="support")mix(b)
    }
    return {rows,states,contradictions,nonlinear}
  }
  function replay(f,records){
    let state=null,tot={decisions:0,attempts:0,erasures:0,paid:0,regret:0,wrong:0,coverage:0,novel_effective_context_checks:0};
    for(const z of records){
      const [c,j,ai,t,start,obsCode,attempts,a,end,bal,loss,flag]=z;
      if(t===0){
        let ss=BigInt(seedFor(f,c,j)),rr=()=>{ss=(ss*1664525n+1013904223n)%4294967296n;return Number(ss)/4294967296};
        const sample=()=>{let q=rr(),u=rr();return Math.floor(u*(q<.5?32:2048))};
        let law=sample(),p=Math.floor(rr()*2),last=Math.floor(rr()*2),tape=[];
        for(let k=0;k<16;k++){
          let raw=Math.floor(rr()*(f===1?8:16))+(f===1&&k>=8?8:0);
          tape.push([raw,law,rr(),rr(),rr(),rr()]);
          let flip=rr(),replace=sample();if(f===2&&flip<.125)law=replace
        }
        state={c,j,ai,p,last,b:8,tape,t:0,flag:false}
      }
      check(state.c===c&&state.j===j&&state.ai===ai&&state.t===t&&state.p===start,"replay order");
      const [raw,w,u,v,e0,e1]=state.tape[t];
      const evaluate=(x)=>{
        let a=x%2,b=Math.floor(x/2)%2,c=Math.floor(x/4)%2,d=Math.floor(x/8)%2;
        let fs=[1,a,b,c,d,a*b,b*c,c*d,a*d,a*b*c,b*c*d];
        return fs.reduce((s,f,i)=>s+f*(Math.floor(w/Math.pow(2,i))%2),0)%2
      };
      let m=M[(c+t)%4],bit=evaluate(raw^state.p),o;
      if(m==="missing")o=[2,2,2];else{
        let g=m==="stale"?state.last:m==="conflict"?+(u>=.5):u>=.75?1-bit:bit;
        o=[g,m==="conflict"?1-g:g,v>=2/3?1-bit:bit];state.last=g
      }
      check(obsCode===o[0]+3*o[1]+9*o[2],"replay sensors");
      let seen=[false,false];check(attempts.length<=2,"replay attempts");
      for(let code of attempts){
        let q=Math.floor(code/3),r=code%3;check(q<2,"replay legal q");
        let erased=!seen[q]&&[e0,e1][q]<.25,ctx=(raw^state.p)^(q===1?6:0);
        check(r===(erased?2:evaluate(ctx)),"replay paid reply");
        seen[q]=true;let price=q===0?2:3;state.b-=price;check(state.b>=0,"replay overspend");
        if(q===1)state.p=1-state.p;
        tot.attempts++;tot.erasures+=+erased;tot.paid+=price
      }
      if(f===1){check(Math.floor((raw^state.p)/8)===(t<8?0:1),"novel transfer context");tot.novel_effective_context_checks++}
      check([0,1,2].includes(a),"legal action");let correct=1+evaluate(raw^state.p),actual=a===0?5:a===correct?0:10;
      if(a===correct)state.p=1-state.p;
      check(actual===loss&&state.p===end&&state.b===bal,"replay costs and movement");
      if(ai===ARMS.indexOf("support")){check(!state.flag||flag===1,"flag cannot silently revive");state.flag=!!flag}
      else check(flag===0,"unexpected support flag");
      state.t++;tot.decisions++;tot.regret+=actual;tot.wrong+=+(actual>0);tot.coverage+=+(a!==0)
    }return tot
  }
  function acceleration(){
    let x=(F,m,b)=>.5+.125*(F/m-b),a=[x(2,1,1),x(2,2,0)],b=[x(4,1,1),x(4,2,0)];
    check(a[0]===a[1]&&a[0]===.625,"identical endpoint");
    check(b[0]===.875&&b[1]===.75,"decision-relevant probe");
    check(b[0]-.04>b[1]+.04&&b[0]-.0625===b[1]+.0625,"error bounds");
    let forces=[1*(2+1),2*(2+0)];check(forces[0]===3&&forces[1]===4,"reverse terminal force");
    return {status:"PASS_ARITHMETIC_WITNESS",force2:a,force4:b,separates_at_004:true,ambiguous_at_00625:true,terminal_forces:forces,passive_cost:.5,informative_probe_cost:.2,matched_Bayes_cost:.2,scope:"toy witness only; closed-loop probes scored in simulator"}
  }
  function intervals(blocks,cand,controls){
    const keys=[],deltas=[],ses=[],means=[];
    for(let f=0;f<3;f++)for(let control of controls[f])for(let m=0;m<3;m++){
      let d=Array.from({length:32},(_,i)=>(m===2?-1:1)*(blocks[f][control][i][m]-blocks[f][cand][i][m]));
      let mu=mean(d),se=Math.sqrt(d.reduce((s,v)=>s+(v-mu)**2,0)/(31*32));
      keys.push([F[f],ARMS[control],m]);deltas.push(d);ses.push(se);means.push(mu)
    }
    let r=rng(44017),maxima=[];
    for(let k=0;k<2500;k++){
      let draws=Array.from({length:3},()=>Array.from({length:32},()=>Math.floor(r()*32))),max=0;
      for(let l=0;l<keys.length;l++)if(ses[l]>EPS){
        let z=mean(draws[F.indexOf(keys[l][0])].map(i=>deltas[l][i]));
        max=Math.max(max,Math.abs(z-means[l])/ses[l])
      }maxima.push(max)
    }
    maxima.sort((a,b)=>a-b);let critical=maxima[Math.ceil(.95*maxima.length)-1],res={};
    for(let k=0;k<keys.length;k++){
      let [f,a,m]=keys[k],key=f+":"+a;
      if(!res[key])res[key]={family:f,control:a,metrics:[]};
      res[key].metrics.push({metric:["cost","quality","coverage"][m],benefit:means[k],lower:means[k]-critical*ses[k],upper:means[k]+critical*ses[k]})
    }
    let entries=Object.values(res);for(let e of entries)e.clears=e.metrics.every((m,i)=>m.lower>[.05,-.01,-.01][i]);
    return {critical,entries,cleared:entries.filter(e=>e.clears).length,total:entries.length,scope:"descriptive development intervals; cluster j across four public cells"}
  }
  const result={status:"PUBLIC_DEVELOPMENT_ONLY",model_count:N,acceleration:acceleration(),family:{},arm_names:ARMS,objective:"(regret+paid)/10; 16 ticks; 8 budget; 2 attempts",limitations:"No full multistep exact solution for this 2048-law pilot; compute-matched stronger planner and original control-role qualification still required before CG2 can pass."};
  const raw={},blocks=[],controlRoster=[];
  for(let f=0;f<3;f++){
    let rows=[],states=Array(ARMS.length).fill(0),contradictions=Array(ARMS.length).fill(0),nonlinear=0;
    let b=Array.from({length:ARMS.length},()=>Array.from({length:32},()=>[0,0,0]));
    // Reference/control rolls first; do not use their private trajectory when running candidates.
    for(const a of [0,1,2,3,4,5,6,9,7,8])for(let c=0;c<4;c++)for(let j=0;j<32;j++){
      let z=run(f,c,j,a);states[a]+=z.states;contradictions[a]+=z.contradictions;if(a===0)nonlinear+=z.nonlinear;
      for(const r of z.rows){
        let charge=r[6].reduce((v,q)=>v+PR[Math.floor(q/3)],0);
        b[a][j][0]+=(charge+r[10])/(10*4*H);b[a][j][1]+=+(r[10]>0)/(4*H);b[a][j][2]+=+(r[7]!==0)/(4*H)
      }
      rows.push(...z.rows)
    }
    const aud=replay(f,rows),stats={};for(let a=0;a<ARMS.length;a++)stats[ARMS[a]]={normalized:mean(b[a].map(v=>v[0])),wrong:mean(b[a].map(v=>v[1])),coverage:mean(b[a].map(v=>v[2])),planning_states:states[a],latched_contradiction_episodes:contradictions[a]};
    let single=stats.single0.normalized<stats.single2.normalized?1:2,strong=stats.joint.normalized<stats.budget_aware.normalized?"joint":"budget_aware";
    let controls=[0,single,3,4,5,6,9];controlRoster.push(controls);
    result.family[F[f]]={stats,best_single:ARMS[single],strongest_memory_aware:strong,oracle_floor:0,headroom:stats[strong].normalized,headroom_exceeds_005:stats[strong].normalized>.05,replay:aud,non_affine_law_ticks_in_joint:nonlinear};
    // Store in independent family/cell files, preserving complete records.
    raw[F[f]]=rows;blocks.push(b)
  }
  result.comparisons={support:intervals(blocks,7,controlRoster),causal_value:intervals(blocks,8,controlRoster)};
  result.verdict=Object.values(result.family).every(x=>x.headroom_exceeds_005)?"HEADROOM_PRESENT_CANDIDATE_SCREENING":"HEADROOM_FAIL";
  return {summary:result,raw}
}
if(require.main===module){const fs=require("node:fs"),path=require("node:path"),out=process.argv[2];if(!out)throw Error("usage: node compositional_pilot.js NEW_OUTPUT_DIR");fs.mkdirSync(out,{recursive:false});const r=compositionalPilot();fs.writeFileSync(path.join(out,"compositional_summary.json"),JSON.stringify(r.summary,null,2)+"\n");for(const [name,rows] of Object.entries(r.raw))for(let c=0;c<4;c++)fs.writeFileSync(path.join(out,"compositional_"+name+"_"+c+".json"),JSON.stringify(rows.filter(z=>z[0]===c))+"\n");console.log(JSON.stringify(r.summary,null,2));}
module.exports=compositionalPilot;
