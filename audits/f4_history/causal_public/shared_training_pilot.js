"use strict";
function sharedTrainingPilot(){
  "use strict";
  const F=["persistent","transfer","switch"], CELLS=["fresh","stale","conflict","missing"], H=24,B=8,X=16,Q=8,N=112,GAM=.85,L=4,EPS=1e-12;
  const ARMS=["joint","single0","single2","independent","passive","always","product_budget","empirical_budget","mixture_budget","two_step","forecast","candidate","no_probe","masked","swapped"];
  const check=(b,m)=>{if(!b)throw Error(m)};
  const avg=a=>a.reduce((s,x)=>s+x,0)/a.length;
  function rng(seed){let s=seed>>>0;return ()=>{s=(Math.imul(s,1664525)+1013904223)>>>0;return s/4294967296}}
  function normal(r){return Math.sqrt(-2*Math.log(Math.max(r(),1e-15)))*Math.cos(2*Math.PI*r())}
  function perm(r,n){let a=Array.from({length:n},(_,i)=>i);for(let j=n-1;j>0;j--){let k=Math.floor(r()*(j+1));[a[j],a[k]]=[a[k],a[j]]}return a}
  function unit(v){let m=avg(v),sd=Math.sqrt(avg(v.map(x=>(x-m)**2)));return v.map(x=>(x-m)/Math.max(sd,1e-6))}
  const grid=Array.from({length:X},(_,x)=>[(x%4-1.5)/1.5,(Math.floor(x/4)-1.5)/1.5]);
  function primitive(r,m){
    const phase=6.283185307179586*r(),freq=1.2+2.1*r(),angle=6.283185307179586*r(),a=.2+.5*r(),b=.2+.5*r();
    const v=grid.map(([x,y])=>m===0?Math.sin(freq*x+phase)+a*y+b*x*y:m===1?Math.cos(freq*y+phase)+a*x-b*x*y:Math.tanh(2*(Math.cos(angle)*x+Math.sin(angle)*y)+.6*Math.sin(phase))+a*Math.sin(freq*x*y+phase)+b*x*y);
    return unit(v)
  }
  function combine(maps,scales,interact){
    return Array.from({length:X},(_,x)=>maps.reduce((s,m,j)=>s+scales[j]*m[x],0)/Math.sqrt(maps.length)+(interact&&maps.length>=2?.18*scales[0]*maps[0][x]*scales[1]*maps[1][x]:0))
  }
  const rtrain=rng(0x8d10a6e7), hidden=Array.from({length:3},(_,m)=>Array.from({length:4},()=>primitive(rtrain,m)));
  const source={isolated:[],pairs:[]},learned=Array.from({length:3},()=>[]);
  for(let m=0;m<3;m++)for(let k=0;k<4;k++){
    const repeats=Array.from({length:4},()=>hidden[m][k].map(y=>y+.06*normal(rtrain)));
    source.isolated.push({port:m,regime:k,repeats});
    learned[m][k]=Array.from({length:X},(_,x)=>avg(repeats.map(v=>v[x])))
  }
  for(let j=0;j<48;j++){
    const ports=perm(rtrain,3).slice(0,2).sort(),ids=ports.map(()=>Math.floor(rtrain()*4)),scales=ports.map(()=>.65+.70*rtrain());
    const v=combine(ports.map((m,i)=>hidden[m][ids[i]]),scales,true).map(y=>y+.06*normal(rtrain));
    source.pairs.push({ports,response:v})
  }
  const models=[];
  for(let a=0;a<4;a++)for(let b=0;b<4;b++)for(let c=0;c<4;c++)models.push(combine([learned[0][a],learned[1][b],learned[2][c]],[1,1,1],false));
  models.push(...source.pairs.map(s=>s.response));check(models.length===N,"library size");
  const signs=Array.from({length:X},(_,x)=>Float64Array.from(models,v=>v[x]>=0?1:-1)),sig=x=>1/(1+Math.exp(-x/.20));
  const prob=Array.from({length:X},(_,x)=>Float64Array.from(models,v=>sig(v[x])));
  const priors={product:Float64Array.from(models,(_,i)=>i<64?1/64:0),empirical:Float64Array.from(models,(_,i)=>i>=64?1/48:0),mixture:Float64Array.from(models,(_,i)=>i<64?.5/64:.5/48)};
  const priorSign=Object.fromEntries(Object.entries(priors).map(([k,b])=>[k,signs.map(s=>s.reduce((a,v,i)=>a+v*b[i],0))]));
  function target(r){let ids=Array.from({length:3},()=>Math.floor(r()*4)),scales=Array.from({length:3},()=>.65+.70*r());return combine(ids.map((k,m)=>hidden[m][k]),scales,true)}
  function seedFor(f,c,j){return (0x9d7a4b31^Math.imul(f+1,0x9e3779b1)^Math.imul(c+1,0x85ebca77)^Math.imul(j+1,0xc2b2ae3d))>>>0}
  function gen(f,c,j){
    let r=rng(seedFor(f,c,j)),cat=perm(r,X),contacts=perm(r,X).slice(0,Q),bank=Math.floor(r()*2),last=Math.floor(r()*2),law=target(r),rows=[];
    for(let t=0;t<H;t++){
      let off=f===1&&t>=12?8:0,task=[cat[off+Math.floor(r()*8)],cat[off+Math.floor(r()*8)]],flip=Math.floor(r()*2),g=r(),h=r(),erase=Array.from({length:Q},()=>r()<.25),u=Array.from({length:Q},()=>[r(),r()]);
      rows.push({task,flip,g,h,erase,u,law});
      let change=r()<1/12,replacement=target(r);if(f===2&&change)law=replacement
    }
    return {contacts,bank,last,rows}
  }
  function mode(c,t){return (c+t)%4}
  function obs(r,c,t,p,last){
    let m=mode(c,t),x=r.task[p],y=+(r.law[x]>=0),a=c===3&&t>=12?.5:.70;
    if(m===3)return [null,null,null];
    let g=m===1?last:m===2?+(r.g>=.5):r.g<a?y:1-y;
    return [g,m===2?1-g:g,r.h<.65?y:1-y]
  }
  function likelihood(m,x,o,arm,i){
    let y=+(signs[x][i]>0),v=1;
    if(m===0&&arm!=="single2"){
      v*=o[0]===y?.70:.30;
      if(arm==="independent")v*=o[1]===y?.70:.30
    }
    if(m!==3&&arm!=="single0")v*=o[2]===y?.65:.35;
    return v
  }
  function update(b,fn){
    let a=new Float64Array(N),sum=0;for(let i=0;i<N;i++){a[i]=b[i]*fn(i);sum+=a[i]}
    if(sum<=EPS)return [sum,null];
    for(let i=0;i<N;i++)a[i]/=sum;return [sum,a]
  }
  function observe(b,m,x,o,arm){if(m===3)return b;const [mass,post]=update(b,i=>likelihood(m,x,o,arm,i));check(mass>0,"sensor zero mass");return post}
  function mix(b,prior,f){if(f!==2)return b;let a=new Float64Array(N);for(let i=0;i<N;i++)a[i]=(11*b[i]+prior[i])/12;return a}
  function posteriorQuery(b,x,y){let [m,a]=update(b,i=>y?prob[x][i]:1-prob[x][i]);check(m>0,"reply mass");return [m,a]}
  function branches(b,x,erasure){
    let z=[];if(erasure>0)z.push([erasure,b]);
    for(let y=0;y<2;y++){let [m,a]=posteriorQuery(b,x,y);z.push([(1-erasure)*m,a])}
    return z
  }
  function predictiveEvents(b,m,x,arm){
    if(m===3)return [[1,b]];
    let z=[],gmax=m===0?2:1;
    for(let g=0;g<gmax;g++)for(let h=0;h<2;h++){
      let [mass,post]=update(b,i=>likelihood(m,x,[g,g,h],arm,i));if(mass>EPS)z.push([mass,post])
    }
    check(Math.abs(z.reduce((s,x)=>s+x[0],0)-1)<1e-8,"future sensor probability");
    return z
  }
  function signMass(b,x,ops){let s=0,a=signs[x];for(let i=0;i<N;i++)s+=b[i]*a[i];ops.marginal+=N;return s}
  function risk(b,x,ops){return 5*(1-Math.abs(signMass(b,x,ops)))}
  function chooseAction(b,x,arm,ops){
    let m=signMass(b,x,ops);return (arm==="passive"||arm==="always")&&Math.abs(m)<1-EPS?0:m>=0?2:1
  }
  function makePlanner(f,c,pub,arm,pkey,ops){
    const pri=priors[pkey],pm=priorSign[pkey],menu=pub.contacts,discount=Array.from({length:L+1},(_,k)=>Math.pow(GAM,k)),survival=Array.from({length:L+1},(_,k)=>f===2?Math.pow(11/12,k):1);
    const future=(arm==="forecast"||arm==="candidate");
    const curTree=arm==="joint"||arm==="single0"||arm==="single2"||arm==="independent"||arm==="two_step"||arm==="forecast";
    const onlyNow=arm==="joint"||arm==="single0"||arm==="single2"||arm==="independent";
    const noProbe=arm==="passive"||arm==="no_probe";
    function basic(b,t,p,len=onlyNow?1:L){
      let v=0;for(let k=0;k<len&&t+k<H;k++){
        let x=pub.rows[t+k].task[p],s=signMass(b,x,ops);
        v+=discount[k]*5*(1-Math.abs(survival[k]*s+(1-survival[k])*pm[x]));
        p^=pub.rows[t+k].flip
      }ops.scores++;return v
    }
    function price(t,budget){
      if(onlyNow||arm==="always")return 2;
      // Shared, prospective resource shadow price; actual accounting is always exactly 2.
      return 2+.75*(H-t-1)/(H-1)*(1-(budget-2)/B)
    }
    function nextPurchase(b,t,p,bal){
      // Exact one-step option with the shared remaining-horizon forecast.
      let best=basic(b,t,p,L-1);
      if(bal<2)return best;
      for(let q=0;q<Q;q++){
        let val=price(t,bal);
        for(let [w,z] of branches(b,menu[q],.25))val+=w*basic(z,t,p^1,L-1);
        ops.proposals++;if(val<best)best=val
      }
      return best
    }
    function forecast(b,t,p,bal,option){
      let v=risk(b,pub.rows[t].task[p],ops);if(t+1>=H)return v;
      const u=p^pub.rows[t].flip,post=mix(b,pri,f),m=mode(c,t+1),x=pub.rows[t+1].task[u];
      for(let [w,z] of predictiveEvents(post,m,x,"joint")){
        v+=GAM*w*(option?nextPurchase(z,t+1,u,bal):basic(z,t+1,u,L-1))
      }
      return v
    }
    function score(b,t,p,bal){return future?forecast(b,t,p,bal,arm==="candidate"):basic(b,t,p)}
    function immediateTree(b,t,p,bal,n,seen){
      let best={v:score(b,t,p,bal),q:-1};
      if(bal<2||n>=2||noProbe)return best;
      // Exhaustive legal within-tick first and second attempts for the matched depth-two controls.
      for(let q=0;q<Q;q++){
        let val=price(t,bal),e=seen===q?0:.25;
        for(let [w,z] of branches(b,menu[q],e)){
          let tail=curTree&&n===0&&bal>=4?immediateTree(z,t,p^1,bal-2,1,q).v:score(z,t,p^1,bal-2);
          val+=w*tail
        }
        ops.proposals++;if(val<best.v-EPS)best={v:val,q}
      }
      return best
    }
    return (b,t,p,bal,n,seen)=>{
      if(bal<2||n>=2||noProbe)return -1;
      if(arm==="always"){let best={v:Infinity,q:0};for(let q=0;q<Q;q++){let v=0;for(let [w,z] of branches(b,menu[q],seen===q?0:.25))v+=w*risk(z,pub.rows[t].task[p^1],ops);ops.proposals++;if(v<best.v-EPS)best={v,q}}return best.q}
      return immediateTree(b,t,p,bal,n,seen).q
    }
  }
  function run(f,c,j,arm,pub,sourceTrace){
    const key=arm==="product_budget"?"product":arm==="empirical_budget"?"empirical":"mixture",prior=priors[key],ops={scores:0,marginal:0,proposals:0};
    let belief=Float64Array.from(prior),bank=pub.bank,bal=B,last=pub.last,rows=[];
    const plan=makePlanner(f,c,pub,arm,key,ops);
    for(let t=0;t<H;t++){
      let r=pub.rows[t],start=bank,m=mode(c,t),o=obs(r,c,t,bank,last);
      if(o[0]!==null)last=o[0];
      belief=observe(belief,m,r.task[bank],o,arm);
      let attempts=[],seen=-1,n=0;
      while(n<2&&bal>=2){
        let q=arm==="masked"||arm==="swapped"?(sourceTrace[t].attempts[n]?.[0]??-1):plan(belief,t,bank,bal,n,seen);
        if(q<0)break;check(q<Q,"query range");
        let rep=seen===q,erased=!rep&&r.erase[q],y=erased?null:+(r.u[q][rep?1:0]<sig(r.law[pub.contacts[q]]));
        bal-=2;bank^=1;n++;seen=q;attempts.push([q,y]);
        if(y!==null&&arm!=="masked")belief=posteriorQuery(belief,pub.contacts[q],arm==="swapped"?1-y:y)[1]
      }
      let a=chooseAction(belief,r.task[bank],arm,ops),truth=+(r.law[r.task[bank]]>=0),loss=a===0?5:a===1+truth?0:10,confidence=signMass(belief,r.task[bank],ops);
      bank^=r.flip;rows.push({c,j,arm,t,start,obs:o,attempts,a,end:bank,budget:bal,loss,confidence});
      belief=mix(belief,prior,f)
    }
    return {rows,ops}
  }
  // Independent replay: BigInt PRNG, independent primitive arithmetic, source-map reconstruction,
  // explicit likelihood products and recomputation of every action and charge.
  function independent(){
    function rand(seed){let s=BigInt(seed>>>0);return ()=>{s=(1664525n*s+1013904223n)%4294967296n;return Number(s)/4294967296}}
    function shuffle(r,n){let v=[];for(let i=0;i<n;i++)v.push(i);for(let k=n;k>1;k--){let j=Math.floor(r()*k),x=v[k-1];v[k-1]=v[j];v[j]=x}return v}
    function standard(v){let mu=v.reduce((s,x)=>s+x,0)/v.length,ss=v.reduce((s,x)=>s+(x-mu)*(x-mu),0)/v.length;return v.map(x=>(x-mu)/Math.sqrt(Math.max(ss,1e-12)))}
    let r=rand(0x8d10a6e7),base=[];
    for(let m=0;m<3;m++){
      let ms=[];for(let k=0;k<4;k++){
        let ph=2*Math.PI*r(),fr=1.2+2.1*r(),an=2*Math.PI*r(),a=.2+.5*r(),b=.2+.5*r(),v=[];
        for(let ix=0;ix<16;ix++){
          let x=(ix%4-1.5)/1.5,y=(Math.floor(ix/4)-1.5)/1.5;
          v.push(m===0?Math.sin(fr*x+ph)+a*y+b*x*y:m===1?Math.cos(fr*y+ph)+a*x-b*x*y:Math.tanh(2*(Math.cos(an)*x+Math.sin(an)*y)+.6*Math.sin(ph))+a*Math.sin(fr*x*y+ph)+b*x*y)
        }ms.push(standard(v))
      }base.push(ms)
    }
    function gauss(){return Math.cos(2*Math.PI*(r._second??0))}
    // Recompute source noise without accessing the agent's learned library.
    let replayLearn=Array.from({length:3},()=>[]),error=0,sourceChecks=0;
    const near=(a,b)=>{error=Math.max(error,Math.abs(a-b));check(Math.abs(a-b)<1e-10,"independent numeric mismatch")};
    for(let m=0;m<3;m++)for(let k=0;k<4;k++){
      let vals=[];for(let l=0;l<4;l++){
        let v=[];for(let x=0;x<X;x++){let u=r(),w=r();v.push(base[m][k][x]+.06*Math.sqrt(-2*Math.log(Math.max(u,1e-15)))*Math.cos(2*Math.PI*w));near(v[x],source.isolated[4*m+k].repeats[l][x]);sourceChecks++}vals.push(v)
      }replayLearn[m][k]=Array.from({length:X},(_,x)=>vals.reduce((s,v)=>s+v[x]/4,0))
    }
    const lib=[];for(let a=0;a<4;a++)for(let b=0;b<4;b++)for(let c=0;c<4;c++)lib.push(Array.from({length:X},(_,x)=>(replayLearn[0][a][x]+replayLearn[1][b][x]+replayLearn[2][c][x])/Math.sqrt(3)));
    for(let j=0;j<48;j++){
      const ports=shuffle(r,3).slice(0,2).sort(),ids=[Math.floor(4*r()),Math.floor(4*r())],sc=[.65+.7*r(),.65+.7*r()],v=[];
      for(let x=0;x<X;x++){
        let a=base[ports[0]][ids[0]][x]*sc[0],b=base[ports[1]][ids[1]][x]*sc[1],u=r(),w=r();
        v.push((a+b)/Math.sqrt(2)+.18*a*b+.06*Math.sqrt(-2*Math.log(Math.max(u,1e-15)))*Math.cos(2*Math.PI*w));near(v[x],source.pairs[j].response[x]);sourceChecks++
      }lib.push(v)
    }
    for(let i=0;i<N;i++)for(let x=0;x<X;x++)near(lib[i][x],models[i][x]);
    function independentTape(f,c,j){
      let r=rand(seedFor(f,c,j)),catalog=shuffle(r,16),qs=shuffle(r,16).slice(0,8),p=Math.floor(2*r()),last=Math.floor(2*r());
      function law(){let k=[Math.floor(r()*4),Math.floor(r()*4),Math.floor(r()*4)],s=[.65+.7*r(),.65+.7*r(),.65+.7*r()];return Array.from({length:16},(_,x)=>{let a=s[0]*base[0][k[0]][x],b=s[1]*base[1][k[1]][x],c=s[2]*base[2][k[2]][x];return (a+b+c)/Math.sqrt(3)+.18*a*b})}
      let v=law(),tape=[];for(let t=0;t<H;t++){
        let offset=f===1&&t>=12?8:0,task=[catalog[offset+Math.floor(8*r())],catalog[offset+Math.floor(8*r())]],flip=Math.floor(2*r()),u=r(),w=r(),erasures=[],replies=[];
        for(let q=0;q<8;q++)erasures.push(r()<.25);
        for(let q=0;q<8;q++)replies.push([r(),r()]);
        tape.push({task,flip,u,w,erasures,replies,v});let ch=r()<1/12,replace=law();if(f===2&&ch)v=replace
      }return {p,last,qs,tape}
    }
    let counts={source_values:sourceChecks,library_values:N*X,decisions:0,attempts:0,erasures:0,paid:0,loss:0,quality:0,coverage:0};
    function replay(f,records){
      let state=null;
      for(const row of records){
        const {c,j,arm,t,start,obs:observed,attempts,a,end,budget,loss,confidence}=row;
        if(t===0){
          let e=independentTape(f,c,j),kind=arm==="product_budget"?"product":arm==="empirical_budget"?"empirical":"mixture",prior=Array.from({length:N},(_,i)=>kind==="product"?(i<64?1/64:0):kind==="empirical"?(i>=64?1/48:0):i<64?1/128:1/96);
          state={...e,c,j,arm,t:0,bal:8,prior,b:prior.slice()}
        }
        check(state.c===c&&state.j===j&&state.arm===arm&&state.t===t&&state.p===start,"independent record order");
        let d=state.tape[t],m=(c+t)%4,x=d.task[state.p],y=+(d.v[x]>=0),o;
        if(m===3)o=[null,null,null];else{
          let g=m===1?state.last:m===2?+(d.u>=.5):d.u<(c===3&&t>=12?.5:.7)?y:1-y;
          o=[g,m===2?1-g:g,d.w<.65?y:1-y];state.last=g
        }
        check(JSON.stringify(o)===JSON.stringify(observed),"independent sensor");
        const renorm=()=>{let z=state.b.reduce((s,v)=>s+v,0);check(z>0,"replay nonzero");state.b=state.b.map(v=>v/z)};
        if(m!==3){for(let i=0;i<N;i++){let v=+(lib[i][x]>=0),l=1;if(m===0&&arm!=="single2"){l*=o[0]===v?.7:.3;if(arm==="independent")l*=o[1]===v?.7:.3}if(arm!=="single0")l*=o[2]===v?.65:.35;state.b[i]*=l}renorm()}
        check(attempts.length<=2,"attempt cap");let previous=-1;
        for(let [q,reply] of attempts){
          check(Number.isInteger(q)&&q>=0&&q<8&&state.bal>=2,"legal charge");
          let xx=state.qs[q],repeat=q===previous,erased=!repeat&&d.erasures[q],z=erased?null:+(d.replies[q][+repeat]<1/(1+Math.exp(-5*d.v[xx])));
          check(z===reply,"paid reply");state.bal-=2;state.p^=1;previous=q;counts.attempts++;counts.paid+=2;counts.erasures+=+erased;
          if(z!==null&&arm!=="masked"){if(arm==="swapped")z=1-z;for(let i=0;i<N;i++){let p=1/(1+Math.exp(-5*lib[i][xx]));state.b[i]*=z?p:1-p}renorm()}
        }
        x=d.task[state.p];let v=state.b.reduce((s,p,i)=>s+p*(lib[i][x]>=0?1:-1),0);near(v,confidence);
        let decision=(arm==="passive"||arm==="always")&&Math.abs(v)<1-1e-12?0:v>=0?2:1;
        // Near exact ties can have opposite floating summation signs; both are Bayes-optimal under the model.
        check(a===decision||(a!==0&&decision!==0&&Math.abs(v)<1e-12),"posterior action");
        let correct=1+ +(d.v[x]>=0),regret=a===0?5:a===correct?0:10;
        state.p^=d.flip;check(regret===loss&&state.p===end&&state.bal===budget,"independent trajectory/score");
        if(f===2)state.b=state.b.map((v,i)=>(11*v+state.prior[i])/12);
        state.t++;counts.decisions++;counts.loss+=loss;counts.quality+=+(loss===0);counts.coverage+=+(a!==0)
      }
    }
    return {replay,receipt:()=>({...counts,max_numeric_residual:error,status:"PASS_INDEPENDENT_SOURCE_POSTERIOR_TRAJECTORY_ACCOUNTING"})}
  }
  const verifier=independent(),raw={},summary={status:"PUBLIC_DEVELOPMENT_ONLY",family:{},model_count:N,source:{isolated_regimes:12,isolated_repeats:48,paired_regimes:48,novel_three_port_target:true},planning:{horizon:L,discount:GAM,approximation:"Forecast ignores later passive sensors after next opportunity and later adaptive probes; candidate integrates one future paid option; all controls receive same legal source corpus and exact finite mixture.",shadow_price:"2+.75*(H-t-1)/(H-1)*(1-(budget-2)/8); actual price 2",quality:"1 - fraction of positive-regret actions",compute:"operation counts, not equalized wall-clock compute"},comparisons:{}},blocks=[],roster=[];
  for(let f=0;f<3;f++){
    let rec=[],stat={},blk=Object.fromEntries(ARMS.map(a=>[a,Array.from({length:16},()=>[0,0,0])])),ops=Object.fromEntries(ARMS.map(a=>[a,{scores:0,proposals:0,marginal:0}]));
    for(let c=0;c<4;c++)for(let j=0;j<16;j++){
      const p=gen(f,c,j);let candidate=null;
      for(let arm of ARMS){
        let res=run(f,c,j,arm,p,candidate);
        if(arm==="candidate")candidate=res.rows;
        for(let k of Object.keys(res.ops))ops[arm][k]+=res.ops[k];
        for(let z of res.rows){let b=blk[arm][j];b[0]+=(2*z.attempts.length+z.loss)/(10*4*H);b[1]+=+(z.loss===0)/(4*H);b[2]+=+(z.a!==0)/(4*H)}
        rec.push(...res.rows)
      }
    }
    verifier.replay(f,rec);
    for(let arm of ARMS)stat[arm]={cost:avg(blk[arm].map(z=>z[0])),quality:avg(blk[arm].map(z=>z[1])),coverage:avg(blk[arm].map(z=>z[2])),...ops[arm]};
    let single=stat.single0.cost<stat.single2.cost?"single0":"single2",controls=["joint",single,"independent","passive","always","product_budget","empirical_budget","mixture_budget","two_step","forecast"];
    let strongest=controls.reduce((a,b)=>stat[a].cost<=stat[b].cost?a:b);
    summary.family[F[f]]={stats:stat,best_single:single,strongest,oracle_floor:0,public_headroom:stat[strongest].cost,headroom_exceeds_005:stat[strongest].cost>.05};
    raw[F[f]]=rec;blocks.push(blk);roster.push(controls)
  }
  function simultaneous(candidate){
    let labels=[],ds=[],mu=[],se=[];
    for(let f=0;f<3;f++)for(let a of roster[f])for(let k=0;k<3;k++){
      let v=Array.from({length:16},(_,i)=>(k===0?1:-1)*(blocks[f][a][i][k]-blocks[f][candidate][i][k]));let m=avg(v),s=Math.sqrt(v.reduce((a,x)=>a+(x-m)**2,0)/(15*16));
      labels.push([f,a,k]);ds.push(v);mu.push(m);se.push(s)
    }
    const r=rng(0x90315c),max=[];
    for(let z=0;z<2500;z++){
      let draws=Array.from({length:3},()=>Array.from({length:16},()=>Math.floor(16*r()))),m=0;
      for(let k=0;k<ds.length;k++)if(se[k]>EPS){let v=avg(draws[labels[k][0]].map(i=>ds[k][i]));m=Math.max(m,Math.abs(v-mu[k])/se[k])}max.push(m)
    }
    max.sort((a,b)=>a-b);let critical=max[Math.ceil(.95*max.length)-1],entries=[];
    for(let i=0;i<labels.length;i+=3){
      const [f,control]=labels[i],metrics={};
      for(let j=0;j<3;j++)metrics[["cost","quality","coverage"][j]]={benefit:mu[i+j],lower:mu[i+j]-critical*se[i+j],upper:mu[i+j]+critical*se[i+j]};
      entries.push({family:F[f],control,metrics,clears:metrics.cost.lower>.05&&metrics.quality.lower>-.01&&metrics.coverage.lower>-.01})
    }return {critical,cleared:entries.filter(e=>e.clears).length,total:entries.length,entries}
  }
  summary.comparisons=simultaneous("candidate");summary.independent=verifier.receipt();summary.verdict=summary.comparisons.cleared===summary.comparisons.total?"DESCRIPTIVE_PUBLIC_PASS_REQUIRES_QUALIFICATION":"CG2_PUBLIC_SCREEN_UNMET";summary.holdout_opened=false;
  return {summary,source,raw}
}
if(require.main===module){const fs=require("node:fs"),path=require("node:path"),out=process.argv[2];if(!out)throw Error("usage: node shared_training_pilot.js NEW_DIRECTORY");fs.mkdirSync(out,{recursive:false});const r=sharedTrainingPilot();for(const [name,data] of Object.entries(r.raw))for(let c=0;c<4;c++)fs.writeFileSync(path.join(out,"shared_"+name+"_"+c+".json"),JSON.stringify(data.filter(z=>z.c===c))+"\n");fs.writeFileSync(path.join(out,"shared_training_source.json"),JSON.stringify(r.source)+"\n");fs.writeFileSync(path.join(out,"shared_training_summary.json"),JSON.stringify(r.summary,null,2)+"\n");console.log(JSON.stringify(r.summary,null,2));}
module.exports=sharedTrainingPilot;
