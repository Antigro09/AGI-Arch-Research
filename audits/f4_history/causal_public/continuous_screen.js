"use strict";
function continuousPilot(source){
  "use strict";
  const N=16,H=24,Q=8,B=8,FS=["persistent","transfer","switch"],EPS=1e-12;
  function rng(s,big=false){if(big){let a=BigInt(s>>>0);return ()=>{a=(a*1664525n+1013904223n)%4294967296n;return Number(a)/4294967296}}let a=s>>>0;return ()=>{a=(Math.imul(a,1664525)+1013904223)>>>0;return a/4294967296}}
  const avg=a=>a.reduce((s,x)=>s+x,0)/a.length,check=(b,m)=>{if(!b)throw Error(m)},quant=(a,p)=>{let v=a.slice().sort((x,y)=>x-y),x=p*(v.length-1),i=Math.floor(x);return v[i]+(v[Math.min(i+1,v.length-1)]-v[i])*(x-i)};
  const maps=Array.from({length:3},()=>[]);
  for(const r of source.isolated)maps[r.port][r.regime]=Array.from({length:N},(_,x)=>avg(r.repeats.map(a=>a[x])));
  check(source.isolated.length===12&&source.pairs.length===48,"source");
  function fit(cols,y){
    const k=cols.length,m=Array.from({length:k},(_,i)=>Array.from({length:k+1},(_,j)=>cols[i].reduce((s,v,x)=>s+v*(j===k?y[x]:cols[j][x]),0)+(i===j?1e-6:0)));
    for(let i=0;i<k;i++){
      let p=i;for(let j=i+1;j<k;j++)if(Math.abs(m[j][i])>Math.abs(m[p][i]))p=j;[m[i],m[p]]=[m[p],m[i]];let d=m[i][i];if(Math.abs(d)<EPS)return null;
      for(let j=i;j<=k;j++)m[i][j]/=d;for(let j=0;j<k;j++)if(j!==i){let a=m[j][i];for(let l=i;l<=k;l++)m[j][l]-=a*m[i][l]}
    }
    const a=m.map(r=>r[k]);if(a[0]<=0||a[1]<=0)return null;
    return {a,err:y.reduce((s,v,x)=>s+(v-cols.reduce((z,c,i)=>z+a[i]*c[x],0))**2,0)}
  }
  const fits=[];
  for(const r of source.pairs){
    let ba=null,bi=null;
    for(let i=0;i<4;i++)for(let j=0;j<4;j++){
      const a=maps[r.ports[0]][i],b=maps[r.ports[1]][j],c=a.map((v,x)=>v*b[x]),A=fit([a,b],r.response),I=fit([a,b,c],r.response);
      if(A&&(!ba||A.err<ba.err))ba={...A,ids:[i,j]};if(I&&(!bi||I.err<bi.err))bi={...I,ids:[i,j]}
    }
    check(ba&&bi,"source fit");let s=bi.a.slice(0,2).map(v=>v*Math.sqrt(2));fits.push({ports:r.ports,ids:bi.ids,scales:s,interaction:bi.a[2]/(s[0]*s[1]),errA:ba.err,errI:bi.err,bic:16*Math.log(Math.max(ba.err,EPS)/Math.max(bi.err,EPS))>Math.log(16)})
  }
  const scales=fits.flatMap(r=>r.scales),ks=fits.map(r=>r.interaction),w=(fits.filter(r=>r.bic).length+1)/(fits.length+2),weights=[1-w,w/4,w/4,w/4,w/4];
  function val(ids,s,k,p){return Array.from({length:N},(_,x)=>{let a=s[0]*maps[0][ids[0]][x],b=s[1]*maps[1][ids[1]][x],c=s[2]*maps[2][ids[2]][x];return (a+b+c)/Math.sqrt(3)+k*[0,a*b,a*c,b*c,(a*b+a*c+b*c)/Math.sqrt(3)][p]})}
  const struct=[],additive=[],random=[],R=rng(0xc3a2d91f);
  for(let a=0;a<4;a++)for(let b=0;b<4;b++)for(let c=0;c<4;c++)for(let p=0;p<5;p++){
    let t=16*a+4*b+c,s=[(p+.5)/5,((2*p+t)%5+.5)/5,((3*p+2*t)%5+.5)/5].map(q=>quant(scales,q)),k=quant(ks,((p+t)%5+.5)/5);
    struct.push({v:val([a,b,c],s,k,p),w:weights[p]/64});additive.push({v:val([a,b,c],s,0,0),w:1/320})
  }
  for(let j=0;j<320;j++){let ids=Array.from({length:3},()=>Math.floor(4*R())),s=Array.from({length:3},()=>quant(scales,R())),k=quant(ks,R()),u=R(),p=0;while(p<4&&u>=weights[p]){u-=weights[p];p++}random.push({v:val(ids,s,k,p),w:1/320})}
  const mixed=struct.map(r=>({v:r.v,w:.8*r.w})).concat(source.pairs.map(r=>({v:r.response,w:.2/48})));
  const sigmoid=x=>1/(1+Math.exp(-5*x));
  function make(records){
    let K=records.length,prior=Float64Array.from(records,r=>r.w),sum=prior.reduce((s,v)=>s+v,0);for(let i=0;i<K;i++)prior[i]/=sum;
    const sign=Array.from({length:N},(_,x)=>Float64Array.from(records,r=>r.v[x]>=0?1:-1)),prob=Array.from({length:N},(_,x)=>Float64Array.from(records,r=>sigmoid(r.v[x])));
    return {K,prior,sign,prob,values:records.map(r=>r.v),pm:sign.map(v=>v.reduce((s,x,i)=>s+x*prior[i],0))}
  }
  const models={structured:make(struct),additive:make(additive),mc:make(random),mixed:make(mixed)};
  // Exact F public layouts/tapes. Hidden coefficients are isolated in this scorer.
  function generator(big){
    let r=rng(0x8d10a6e7,big),hidden=[];
    for(let m=0;m<3;m++){
      let a=[];for(let k=0;k<4;k++){
        let phase=2*Math.PI*r(),freq=1.2+2.1*r(),angle=2*Math.PI*r(),u=.2+.5*r(),v=.2+.5*r(),z=Array.from({length:16},(_,i)=>{let x=(i%4-1.5)/1.5,y=(Math.floor(i/4)-1.5)/1.5;return m===0?Math.sin(freq*x+phase)+u*y+v*x*y:m===1?Math.cos(freq*y+phase)+u*x-v*x*y:Math.tanh(2*(Math.cos(angle)*x+Math.sin(angle)*y)+.6*Math.sin(phase))+u*Math.sin(freq*x*y+phase)+v*x*y});
        let mu=avg(z),sd=Math.sqrt(avg(z.map(v=>(v-mu)**2)));a.push(z.map(v=>(v-mu)/Math.max(sd,1e-6)))
      }hidden.push(a)
    }
    function perm(r){let a=Array.from({length:16},(_,i)=>i);for(let j=15;j>0;j--){let k=Math.floor(r()*(j+1));[a[j],a[k]]=[a[k],a[j]]}return a}
    function law(r){let k=Array.from({length:3},()=>Math.floor(r()*4)),s=Array.from({length:3},()=>.65+.70*r());return Array.from({length:16},(_,x)=>{let a=s[0]*hidden[0][k[0]][x],b=s[1]*hidden[1][k[1]][x],c=s[2]*hidden[2][k[2]][x];return (a+b+c)/Math.sqrt(3)+.18*a*b})}
    return (f,c,j)=>{let seed=(0x9d7a4b31^Math.imul(f+1,0x9e3779b1)^Math.imul(c+1,0x85ebca77)^Math.imul(j+1,0xc2b2ae3d))>>>0,r=rng(seed,big),cat=perm(r),contacts=perm(r).slice(0,Q),bank=Math.floor(r()*2),last=Math.floor(r()*2),l=law(r),rows=[];
      for(let t=0;t<H;t++){let off=f===1&&t>=12?8:0,task=[cat[off+Math.floor(r()*8)],cat[off+Math.floor(r()*8)]],flip=Math.floor(r()*2),g=r(),h=r(),erase=Array.from({length:Q},()=>r()<.25),u=Array.from({length:Q},()=>[r(),r()]);rows.push({task,flip,g,h,erase,u,l});let ch=r()<1/12,v=law(r);if(f===2&&ch)l=v}
      return {contacts,bank,last,rows}
    }
  }
  const gen=generator(false),regen=generator(true);
  function obs(r,c,t,p,last){let m=(c+t)%4;if(m===3)return [null,null,null];let y=+(r.l[r.task[p]]>=0),g=m===1?last:m===2?+(r.g>=.5):r.g<(c===3&&t>=12?.5:.7)?y:1-y;return [g,m===2?1-g:g,r.h<.65?y:1-y]}
  function update(M,b,x,y){let p=M.prob[x],z=new Float64Array(M.K),mass=0;for(let i=0;i<M.K;i++){z[i]=b[i]*(y?p[i]:1-p[i]);mass+=z[i]}check(mass>EPS,"reply likelihood");for(let i=0;i<M.K;i++)z[i]/=mass;return [mass,z]}
  function sensor(M,b,x,m,o){
    if(m===3)return [1,b];let z=new Float64Array(M.K),s=0,y=M.sign[x];
    for(let i=0;i<M.K;i++){let a=+(y[i]>0),l=(m===0?(o[0]===a?.7:.3):1)*(o[2]===a?.65:.35);z[i]=b[i]*l;s+=z[i]}
    check(s>EPS,"sensor likelihood");for(let i=0;i<M.K;i++)z[i]/=s;return [s,z]
  }
  function mix(M,b,f){return f===2?Float64Array.from(b,(v,i)=>(11*v+M.prior[i])/12):b}
  function sign(M,b,x,op){let z=0,s=M.sign[x];for(let i=0;i<M.K;i++)z+=b[i]*s[i];op.marginal+=M.K;return z}
  const arms=["additive_budget","mc_budget","mixed_budget","structured_joint","structured_budget","structured_forecast","candidate","structured_no_probe"];
  const key=a=>a.startsWith("additive")?"additive":a.startsWith("mc")?"mc":a.startsWith("mixed")?"mixed":"structured";
  function planner(M,pub,f,c,arm,op){
    let imm=arm==="structured_joint",forecast=arm==="structured_forecast"||arm==="candidate";
    const maxH=imm?1:4,dt=[1,.85,.85**2,.85**3],sur=[1,...[1,2,3].map(i=>f===2?(11/12)**i:1)];
    // This first necessary screen compares exact one-contact branch forecasts.
    // Joint gets exact two-attempt current lookahead. The candidate approximates
    // the timing option by comparing the best next-tick probe after a future report.
    function stop(b,t,p,n=maxH){let z=0;for(let k=0;k<n&&t+k<H;k++){let x=pub.rows[t+k].task[p];z+=dt[k]*5*(1-Math.abs(sur[k]*sign(M,b,x,op)+(1-sur[k])*M.pm[x]));p^=pub.rows[t+k].flip}return z}
    function price(t,bal){return imm?2:2+.75*(H-t-1)/(H-1)*(1-(bal-2)/B)}
    function expected(b,q,seen,fn){let e=seen===q?0:.25,z=e?e*fn(b):0;for(let y=0;y<2;y++){let [w,v]=update(M,b,pub.contacts[q],y);z+=(1-e)*w*fn(v)}return z}
    function one(b,t,p,bal,seen,len=maxH){
      let best={v:stop(b,t,p,len),q:-1};if(bal<2)return best;
      for(let q=0;q<Q;q++){op.proposals++;let v=price(t,bal)+expected(b,q,seen,z=>stop(z,t,p^1,len));if(v<best.v-EPS)best={v,q}}return best
    }
    function future(b,t,p,bal,option){
      let now=5*(1-Math.abs(sign(M,b,pub.rows[t].task[p],op)));if(t+1>=H)return now;
      let u=p^pub.rows[t].flip,x=pub.rows[t+1].task[u],m=(c+t+1)%4,prior=mix(M,b,f);
      function val(v){return option?one(v,t+1,u,bal,-1,3).v:stop(v,t+1,u,3)}
      if(m===3)return now+.85*val(prior);
      for(let g=0;g<(m===0?2:1);g++)for(let h=0;h<2;h++){let [w,z]=sensor(M,prior,x,m,[g,g,h]);now+=.85*w*val(z)}return now
    }
    return (b,t,p,bal,n,seen)=>{
      if(bal<2||n>=2||arm==="structured_no_probe")return -1;
      if(imm&&n===0&&bal>=4){let best={v:stop(b,t,p,1),q:-1};for(let q=0;q<Q;q++){op.proposals++;let v=2+expected(b,q,seen,z=>one(z,t,p^1,bal-2,q,1).v);if(v<best.v-EPS)best={v,q}}return best.q}
      if(!forecast)return one(b,t,p,bal,seen).q;
      // Same finite future sensor forecast; candidate includes one possible
      // paid option next tick on all stop/buy branches.
      let option=arm==="candidate",best={v:future(b,t,p,bal,option),q:-1};
      for(let q=0;q<Q;q++){op.proposals++;let v=price(t,bal)+expected(b,q,seen,z=>future(z,t,p^1,bal-2,option));if(v<best.v-EPS)best={v,q}}
      return best.q
    }
  }
  function run(f,c,j,a,e){
    let M=models[key(a)],b=Float64Array.from(M.prior),bank=e.bank,last=e.last,bal=B,op={proposals:0,marginal:0},rows=[];
    let publicState={contacts:e.contacts,rows:e.rows.map(r=>({task:r.task,flip:r.flip}))},choose=planner(M,publicState,f,c,a,op);
    for(let t=0;t<H;t++){
      let r=e.rows[t],start=bank,o=obs(r,c,t,bank,last);if(o[0]!==null)last=o[0];b=sensor(M,b,r.task[bank],(c+t)%4,o)[1];
      let attempts=[],seen=-1;
      for(let n=0;n<2&&bal>=2;n++){let q=choose(b,t,bank,bal,n,seen);if(q<0)break;let rep=q===seen,y=!rep&&r.erase[q]?null:+(r.u[q][+rep]<sigmoid(r.l[e.contacts[q]]));attempts.push([q,y]);seen=q;bal-=2;bank^=1;if(y!==null)b=update(M,b,e.contacts[q],y)[1]}
      let confidence=sign(M,b,r.task[bank],op),action=confidence>=0?2:1,loss=action===1+ +(r.l[r.task[bank]]>=0)?0:10;bank^=r.flip;
      rows.push({c,j,arm:a,t,start,obs:o,attempts,a:action,end:bank,budget:bal,loss,confidence});b=mix(M,b,f)
    }return {rows,op}
  }
  function replay(f,rows,old){
    let state=null,counts={decisions:0,attempts:0,erasures:0,paid:0,max_posterior_error:0};
    for(let z of rows){let {c,j,arm,t,start,obs:observed,attempts,a,end,budget,loss}=z;
      if(t===0){let e=regen(f,c,j),M=old?null:models[key(arm)];state={e,M,b:M?Array.from(M.prior):null,p:e.bank,last:e.last,bal:8,c,j,arm,t:0}}
      check(state.c===c&&state.j===j&&state.arm===arm&&state.t===t&&state.p===start,"replay order");
      let r=state.e.rows[t],x=r.task[state.p],y=+(r.l[x]>=0),m=(c+t)%4,o;
      if(m===3)o=[null,null,null];else{let g=m===1?state.last:m===2?+(r.g>=.5):r.g<(c===3&&t>=12?.5:.7)?y:1-y;o=[g,m===2?1-g:g,r.h<.65?y:1-y];state.last=g}
      check(JSON.stringify(o)===JSON.stringify(observed),"replay sensor");
      let norm=()=>{let s=state.b.reduce((z,p)=>z+p,0);check(s>0,"replay norm");state.b=state.b.map(v=>v/s)};
      if(!old&&m!==3){for(let i=0;i<state.M.K;i++){let s=+(state.M.values[i][x]>=0);state.b[i]*=(m===0?(o[0]===s?.7:.3):1)*(o[2]===s?.65:.35)}norm()}
      check(attempts.length<=2,"attempt cap");let seen=-1;
      for(let [q,v] of attempts){check(q>=0&&q<Q&&state.bal>=2,"legal charge");let rep=q===seen,xx=state.e.contacts[q],erased=!rep&&r.erase[q],reply=erased?null:+(r.u[q][+rep]<1/(1+Math.exp(-5*r.l[xx])));check(v===reply,"reply replay");state.bal-=2;state.p^=1;seen=q;counts.attempts++;counts.erasures+=+erased;counts.paid+=2;
        if(!old&&v!==null){for(let i=0;i<state.M.K;i++){let p=1/(1+Math.exp(-5*state.M.values[i][xx]));state.b[i]*=v?p:1-p}norm()}
      }
      x=r.task[state.p];let correct=1+ +(r.l[x]>=0);check((a===0?5:a===correct?0:10)===loss,"loss replay");
      if(!old){let v=state.b.reduce((s,p,i)=>s+p*(state.M.values[i][x]>=0?1:-1),0),e=Math.abs(v-z.confidence);counts.max_posterior_error=Math.max(counts.max_posterior_error,e);check(e<1e-9&&(a===(v>=0?2:1)||Math.abs(v)<EPS),"posterior replay");if(f===2)state.b=state.b.map((v,i)=>(11*v+state.M.prior[i])/12)}
      state.p^=r.flip;check(state.p===end&&state.bal===budget,"bank budget");state.t++;counts.decisions++
    }return counts
  }
  function cell(f,c,archived){
    const rows=[],ops=Object.fromEntries(arms.map(a=>[a,{proposals:0,marginal:0}]));
    check(archived.length===5760,"F archive cell complete");const oldReceipt=replay(f,archived,true);
    for(let j=0;j<16;j++){const e=gen(f,c,j);for(let a of arms){let z=run(f,c,j,a,e);rows.push(...z.rows);for(let k of Object.keys(z.op))ops[a][k]+=z.op[k]}}
    const receipt=replay(f,rows,false),blocks={};
    const add=(z,a)=>{if(!blocks[a])blocks[a]=Array.from({length:16},()=>[0,0,0]);let x=blocks[a][z.j];x[0]+=(z.loss+2*z.attempts.length)/(10*H);x[1]+=+(z.loss===0)/H;x[2]+=+(z.a!==0)/H};
    for(let z of archived)add(z,"F:"+z.arm);for(let z of rows)add(z,z.arm);
    return {rows,summary:{f,c,blocks,ops,receipt,oldReceipt,scope:"public necessary screen, finite prior; forecast controls use one-current-attempt forecast, exact immediate joint uses two; no compute-qualified CG2 claim"}}
  }
  return {cell,fit:{fits,scale_quantiles:[.1,.25,.5,.75,.9].map(x=>quant(scales,x)),interaction_quantiles:[.1,.25,.5,.75,.9].map(x=>quant(ks,x)),bic_prefer:fits.filter(r=>r.bic).length,rmse_additive:Math.sqrt(avg(fits.map(r=>r.errA))/16),rmse_interaction:Math.sqrt(avg(fits.map(r=>r.errI))/16),weights,model_sizes:Object.fromEntries(Object.entries(models).map(([k,v])=>[k,v.K]))},arms,FS}
}
if(require.main===module){const fs=require("node:fs"),path=require("node:path"),out=process.argv[2],f=Number(process.argv[3]),c=Number(process.argv[4]),input=process.argv[5]||__dirname;if(!out||![0,1,2].includes(f)||![0,1,2,3].includes(c))throw Error("usage: node continuous_screen.js NEW_OUTPUT_DIRECTORY FAMILY_INDEX CELL_INDEX [F_ARCHIVE_DIRECTORY]");const read=p=>JSON.parse(fs.readFileSync(path.join(input,p),"utf8"));const a=continuousPilot(read("shared_training_source.json"));const r=a.cell(f,c,read("shared_"+a.FS[f]+"_"+c+".json"));fs.mkdirSync(out,{recursive:false});fs.writeFileSync(path.join(out,"traces.json"),JSON.stringify(r.rows)+"\n");fs.writeFileSync(path.join(out,"summary.json"),JSON.stringify(r.summary,null,2)+"\n");fs.writeFileSync(path.join(out,"fit.json"),JSON.stringify(a.fit,null,2)+"\n");console.log(JSON.stringify({fit:a.fit,receipt:r.summary.receipt}));}
module.exports=continuousPilot;
