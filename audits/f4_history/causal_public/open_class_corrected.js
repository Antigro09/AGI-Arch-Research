"use strict";
function openClassPilot(){
 const F=["persistent","transfer","switch"], C=["fresh","stale","conflict","missing"], H=24, L=12, N=25, B=8, NOISE=.08, V=NOISE*NOISE;
 const grid=Array.from({length:N},(_,i)=>[(i%5-2)/2,(Math.floor(i/5)-2)/2]);
 const ARMS=["joint","single","independent","passive","always","horizon","budget","tempered","ensemble","robust","no_probe","reset_truth"];
 const candidate="robust", controls=ARMS.slice(0,9);
 function check(x,msg){if(!x)throw Error(msg)}
 function rng(seed,big=false){let s=seed>>>0;let k=BigInt(s);return ()=>{if(big){k=(1664525n*k+1013904223n)&4294967295n;return Number(k)/4294967296} s=(Math.imul(s,1664525)+1013904223)>>>0;return s/4294967296}}
 function pick(r,a){return a[Math.floor(r()*a.length)]}
 function normal(r){return Math.sqrt(-2*Math.log(Math.max(1e-15,r())))*Math.cos(2*Math.PI*r())}
 function cdf(x){if(x>8)return 1;if(x< -8)return 0;const z=Math.abs(x),t=1/(1+.2316419*z);const p=1-.3989422804014327*Math.exp(-z*z/2)*t*(.319381530+t*(-.356563782+t*(1.781477937+t*(-1.821255978+t*1.330274429))));return x>=0?p:1-p}
 function standard(a){const m=a.reduce((s,x)=>s+x,0)/a.length;const d=Math.sqrt(a.reduce((s,x)=>s+(x-m)**2,0)/a.length);return a.map(x=>(x-m)/Math.max(1e-9,d))}
 function law(r){const a=Array.from({length:20},()=>r()),sgn=()=>r()<.5?-1:1;const signs=Array.from({length:4},sgn);const vals=grid.map(([x,z])=>{
 const ratio=(x+(2*a[0]-1)*z+2*a[1]-1)/(1+(.1+1.8*a[2])*(z+1));
 const sat=Math.tanh((1+3*a[3])*(x+(2*a[4]-1)*z+2*a[5]-1));
 const osc=Math.sin((1+5*a[6])*(x+(2*a[7]-1)*z)+6*a[8]);
 const hinge=Math.max(0,x+(2*a[9]-1)*z+2*a[10]-1)-(.2+1.8*a[11])*Math.max(0,z+(2*a[12]-1)*x+2*a[13]-1);
 return signs[0]*(.1+1.7*a[14])*ratio+signs[1]*(.1+1.7*a[15])*sat+signs[2]*(.1+1.7*a[16])*osc+signs[3]*(.1+1.7*a[17])*hinge+(a[18]-.5)*x*z+(a[19]-.5)*z
 });return standard(vals)}
 function generate(f,c,j,big=false){const seed=(0x9380af2b+Math.imul(f+1,0x9e3779b1)+Math.imul(c+1,0x85ebca6b)+Math.imul(j+1,0xc2b2ae35))>>>0,r=rng(seed,big);let p=+(r()<.5),ys=law(r),last=p;
 const all=Array.from({length:N},(_,i)=>i),left=all.filter(i=>grid[i][0]<=0),right=all.filter(i=>grid[i][0]>0);const menu=[];while(menu.length<8){const q=pick(r,all);if(!menu.includes(q))menu.push(q)}menu.sort((a,b)=>a-b);
 const pub={p,menu,goal:[],shift:[],sensor:[],family:f},secret=[];
 for(let t=0;t<H;t++){let changed=false;if(t&&f===2&&r()<1/12){ys=law(r);changed=true}const region=f===1?(t<H/2?left:right):all;
 pub.goal.push([pick(r,region),pick(r,region)]);pub.shift.push(+(r()<.5));
 const u=r(),v=r();pub.sensor.push([u,v]);
 const erase=menu.map(()=>r()<.25),noise=menu.map(()=>[NOISE*normal(r),NOISE*normal(r)]);secret.push({ys:ys.slice(),erase,noise,changed})}
 return {pub,secret,seed}
 }
 const kernels=[];function addKernel(name,k){const a=new Float64Array(N*N);for(let i=0;i<N;i++)for(let j=0;j<N;j++)a[i*N+j]=k(i,j)+(i===j?1e-6:0);kernels.push({name,a})}
 function rbf(i,j,l){let a=grid[i],b=grid[j];return Math.exp(-((a[0]-b[0])**2+(a[1]-b[1])**2)/(2*l*l))}
 for(const l of [.35,.7,1.3])addKernel("rbf"+l,(i,j)=>.08+.92*rbf(i,j,l));
 addKernel("linear",(i,j)=>.15+grid[i][0]*grid[j][0]+grid[i][1]*grid[j][1]+.08*rbf(i,j,.55));
 addKernel("polynomial",(i,j)=>.1+.55*(.7+grid[i][0]*grid[j][0]+grid[i][1]*grid[j][1])**2+.05*rbf(i,j,.55));
 const primitives=[];
 for(const [name,fun] of [
 ["sat_x",(x,z)=>Math.tanh(2*x)],["sat_z",(x,z)=>Math.tanh(2*z)],["sat_diag",(x,z)=>Math.tanh(2*(x+z))],["sat_anti",(x,z)=>Math.tanh(2*(x-z))],
 ["ratio_x",(x,z)=>x/(2+z)],["ratio_z",(x,z)=>z/(2+x)],["sin_x",(x,z)=>Math.sin(3*x)],["sin_z",(x,z)=>Math.sin(3*z)],
 ["sin_diag",(x,z)=>Math.sin(2.5*(x+z))],["cos_anti",(x,z)=>Math.cos(2.5*(x-z))],["hinge_diag",(x,z)=>Math.max(0,x+z)],["hinge_anti",(x,z)=>Math.max(0,x-z)],
 ["product",(x,z)=>x*z]])primitives.push([name,standard(grid.map(([x,z])=>fun(x,z)))]);
 for(const [name,a] of primitives)addKernel(name,(i,j)=>.05+.75*a[i]*a[j]+.2*rbf(i,j,.7));
 for(const [u,v] of [[0,5],[2,8],[4,10],[7,11],[9,12],[3,6]]){const [na,a]=primitives[u],[nb,b]=primitives[v];addKernel(na+"+"+nb,(i,j)=>.05+.4*a[i]*a[j]+.4*b[i]*b[j]+.15*rbf(i,j,.7))}
 const K=kernels.length, zero=new Float64Array(N);
 function prior(){return kernels.map((k,id)=>({id,w:1/K,m:zero,C:k.a,key:""}))}
 function norm(comps){const s=comps.reduce((n,c)=>n+c.w,0);check(s>0&&Number.isFinite(s),"posterior mass");for(const c of comps)c.w/=s;return comps}
 function resetMixture(cs){const out=cs.map(c=>({...c,w:c.w*11/12}));for(const c of prior()){const same=out.find(d=>d.id===c.id&&d.key==="");if(same)same.w+=c.w/12;else out.push({...c,w:c.w/12})}return norm(out)}
 function update(cs,q,y,tau,key){const logs=cs.map(c=>{const v=c.C[q*N+q]+V,d=y-c.m[q];return Math.log(c.w)+tau*(-.5*(Math.log(v)+d*d/v))});const mx=Math.max(...logs);return norm(cs.map((c,k)=>{
 const v=c.C[q*N+q]+V,d=y-c.m[q],m=new Float64Array(N),cv=new Float64Array(N),C=new Float64Array(N*N);for(let i=0;i<N;i++){cv[i]=c.C[i*N+q];m[i]=c.m[i]+cv[i]*d/v}
 for(let i=0;i<N;i++)for(let j=0;j<N;j++)C[i*N+j]=c.C[i*N+j]-cv[i]*cv[j]/v;
 return {id:c.id,w:Math.exp(logs[k]-mx),m,C,key:c.key+":"+key}
 }))}
 function predict(cs){const p=new Float64Array(N);for(const c of cs)for(let i=0;i<N;i++)p[i]+=c.w*cdf(c.m[i]/Math.sqrt(Math.max(1e-10,c.C[i*N+i])));return p}
 function hypot(cs,q,y,tau,used){const logs=cs.map(c=>{const v=c.C[q*N+q]+V,d=y-c.m[q];return Math.log(c.w)+tau*(-.5*(Math.log(v)+d*d/v))});const mx=Math.max(...logs);const ww=logs.map(x=>Math.exp(x-mx)),z=ww.reduce((s,x)=>s+x,0);const p=new Float64Array(N);for(let k=0;k<cs.length;k++){const c=cs[k],w=ww[k]/z,v=c.C[q*N+q]+V,d=y-c.m[q];if(w<1e-14)continue;for(const i of used){const cv=c.C[i*N+q],m=c.m[i]+cv*d/v,vr=Math.max(1e-10,c.C[i*N+i]-cv*cv/v);p[i]+=w*cdf(m/Math.sqrt(vr))}}return p}
 function moment(cs,q){let m=0,s=0;for(const c of cs){m+=c.w*c.m[q];s+=c.w*(c.C[q*N+q]+V+c.m[q]**2)}return [m,s]}
 const nodes=[-2.8569700138728056,-1.355626179974266,0,1.355626179974266,2.8569700138728056],weights=[.0112574113277207,.2220759220056126,.5333333333333333,.2220759220056126,.0112574113277207];
 function terminal(a,b,i,mode){let p=a[i],q=b?b[i]:p;if(mode==="robust"){const r1=10*(1-Math.min(p,q)),r2=10*Math.max(p,q);return Math.min(r1,r2)>5+1e-10?{a:0,r:5}:r1<=r2?{a:1,r:r1}:{a:2,r:r2}}p=(p+q)/2;return p>=.5?{a:1,r:10*(1-p)}:{a:2,r:10*p}}
 function horizon(pub,t,p,arm){const counts=new Float64Array(N),h=arm==="joint"||arm==="always"?1:H-t;let bank=p;for(let d=0;d<h;d++){const w=(.91**d)*(pub.family===2?(11/12)**d:1);counts[pub.goal[t+d][bank]]+=w;bank^=pub.shift[t+d]}return counts}
 function value(a,b,w,mode){let s=0;for(let i=0;i<N;i++)if(w[i])s+=w[i]*terminal(a,b,i,mode).r;return s}
 function decide(pub,t,p,budget,attempt,seen,arm,ex,te,stats){
 const robust=arm==="robust"||arm==="reset_truth",dual=robust||arm==="ensemble",temp=arm==="tempered",mode=robust?"robust":"mean",cs=temp?te:ex;
 const a=predict(cs),b=dual?predict(te):null;const commit=terminal(a,b,pub.goal[t][p],mode).a;
 if(arm==="passive")return {a:0};if(arm==="no_probe"||budget<2||attempt===2)return {a:commit};
 const am=arm==="single"||arm==="independent"?"joint":arm;
 const stopW=horizon(pub,t,p,am),probeW=horizon(pub,t,p^1,am),used=Array.from({length:N},(_,i)=>i).filter(i=>probeW[i]>0);
 let best=Infinity,qbest=-1;
 const shadow=["budget","tempered","ensemble","robust","reset_truth"].includes(arm)?.45*(H-t)/H*(1+(8-budget)/8):0;
 for(let q=0;q<pub.menu.length;q++){const g=pub.menu[q],m1=moment(cs,g),m2=dual?moment(te,g):m1,mu=(m1[0]+m2[0])/2,sd=Math.sqrt(Math.max(1e-10,(m1[1]+m2[1])/2-mu*mu));
 let ev=0;for(let j=0;j<nodes.length;j++){const y=mu+sd*nodes[j],aa=hypot(cs,g,y,temp?.5:1,used),bb=dual?hypot(te,g,y,.5,used):null;ev+=weights[j]*value(aa,bb,probeW,mode);stats.quadrature++;stats.component_ops+=cs.length+(dual?te.length:0)}
 const er=seen.has(q)?0:.25;const v=2+shadow+er*value(a,b,probeW,mode)+(1-er)*ev;stats.query_evals++;
 if(v<best-1e-12){best=v;qbest=q}}
 return arm==="always"||best+1e-10<value(a,b,stopW,mode)?{q:qbest}:{a:commit}
 }
 function nuisance(pub,c,t,p,last){const [u,v]=pub.sensor[t],flip=(t>=H/2&&c===1)?1:0;const bit=p^flip^+(u<.12);if(c===0)return [bit,bit];if(c===1)return [last,bit];if(c===2)return [bit,bit^1];return [null,null]}
 function regret(ys,g,a){return a===0?5:((ys[g]>=0?1:2)===a?0:10)}
 function run(pub,secret,c,j,arm){let ex=prior(),te=prior(),p=pub.p,last=p,budget=B;const stat={query_evals:0,quadrature:0,component_ops:0};const rows=[];const diagnostic={mask:0,swap:0};let swap=prior();
 for(let t=0;t<H;t++){if(arm==="reset_truth"&&secret[t].changed){ex=prior();te=prior()}
 const n=nuisance(pub,c,t,p,last);last=n[0]===null?last:n[0];const start=p,attempts=[],seen=new Set;let a;
 while(true){const d=decide({menu:pub.menu,goal:pub.goal,shift:pub.shift,family:pub.family},t,p,budget,attempts.length,seen,arm,ex,te,stat);if("a" in d){a=d.a;break}const q=d.q;check(q>=0&&q<pub.menu.length&&budget>=2&&attempts.length<2,"illegal probe");const s=secret[t],er=!seen.has(q)&&s.erase[q],y=er?null:s.ys[pub.menu[q]]+s.noise[q][attempts.length];const key=t+":"+attempts.length;seen.add(q);budget-=2;p^=1;attempts.push([q,y]);if(y!==null){ex=update(ex,pub.menu[q],y,1,key);te=update(te,pub.menu[q],y,.5,key);if(arm===candidate)swap=update(swap,pub.menu[q],-y,1,key)}}
 const g=pub.goal[t][p],r=regret(secret[t].ys,g,a),next=p^pub.shift[t];rows.push([c,j,ARMS.indexOf(arm),t,start,n,attempts,a,p,next,budget,r]);
 if(arm===candidate){diagnostic.mask+=regret(secret[t].ys,g,1)+2*attempts.length;diagnostic.swap+=regret(secret[t].ys,g,terminal(predict(swap),null,g,"mean").a)+2*attempts.length}
 p=next;if(pub.family===2&&t<H-1){ex=resetMixture(ex);te=resetMixture(te);if(arm===candidate)swap=resetMixture(swap)}}
 return {rows,stat,diagnostic}
 }
 // Direct Cholesky conditioning from raw observations, independently of the rank-one implementation.
 function solve(A,b){const n=b.length,l=Array.from({length:n},()=>Array(n).fill(0));for(let i=0;i<n;i++)for(let j=0;j<=i;j++){let z=A[i][j];for(let k=0;k<j;k++)z-=l[i][k]*l[j][k];l[i][j]=i===j?Math.sqrt(z):z/l[j][j]}const y=[];for(let i=0;i<n;i++){let z=b[i];for(let j=0;j<i;j++)z-=l[i][j]*y[j];y[i]=z/l[i][i]}const x=Array(n);for(let i=n-1;i>=0;i--){let z=y[i];for(let j=i+1;j<n;j++)z-=l[j][i]*x[j];x[i]=z/l[i][i]}return [x,l.reduce((s,a,i)=>s+2*Math.log(a[i]),0)]}
 let checks=0,maxError=0;const cases=[[[3,.18],[3,-.27]],[[0,1.5],[24,-.7],[13,.33]],[[5,-.4],[6,.8],[5,.21],[1,-.9]]];
 for(const obs of cases){let cs=prior();obs.forEach(([q,y],i)=>cs=update(cs,q,y,1,i));const log=[];for(const c of cs){const k=kernels[c.id].a,A=obs.map(([q],i)=>obs.map(([r],j)=>k[q*N+r]+(i===j?V:0))),ys=obs.map(x=>x[1]);const [alpha,ld]=solve(A,ys);log.push(-.5*(ld+ys.reduce((s,v,j)=>s+v*alpha[j],0)));for(let i=0;i<N;i++){const a=obs.map(([q])=>k[i*N+q]);const [v]=solve(A,a),mu=a.reduce((s,z,j)=>s+z*alpha[j],0),varr=k[i*N+i]-a.reduce((s,z,j)=>s+z*v[j],0);maxError=Math.max(maxError,Math.abs(mu-c.m[i]),Math.abs(varr-c.C[i*N+i]));checks+=2}}
 const mx=Math.max(...log),z=log.reduce((s,x)=>s+Math.exp(x-mx),0);for(let i=0;i<K;i++){maxError=Math.max(maxError,Math.abs(cs[i].w-Math.exp(log[i]-mx)/z));checks++}}
 check(maxError<1e-8,"numeric conditioning");
 const data={},all={},stats={},diagnostics={},sum={};let replayCount=0,records=0,simulated=0,maxReplayError=0;
 for(let f=0;f<F.length;f++){const fam=F[f];data[fam]={};all[fam]={};stats[fam]={};diagnostics[fam]=[];sum[fam]={};
 for(const arm of ARMS){all[fam][arm]=Array.from({length:L},()=>[0,0,0]);stats[fam][arm]={query_evals:0,quadrature:0,component_ops:0};sum[fam][arm]={cost:0,quality:0,coverage:0}}
 for(let c=0;c<C.length;c++){let cell=[];for(let j=0;j<L;j++){const {pub,secret,seed}=generate(f,c,j);const rr={};for(const arm of ARMS){let r;if(arm==="single"||arm==="independent"){r={rows:rr.joint.rows.map(row=>{let z=row.slice();z[2]=ARMS.indexOf(arm);return z}),stat:{...rr.joint.stat},diagnostic:{mask:0,swap:0}}}else{r=run(pub,secret,c,j,arm);simulated+=r.rows.length}rr[arm]=r;cell.push(...r.rows);records+=r.rows.length;
 for(const k in r.stat)stats[fam][arm][k]+=r.stat[k];if(arm===candidate)diagnostics[fam].push(r.diagnostic);
 for(const row of r.rows){const attempts=row[6],a=row[7],reg=row[11];const v=[(reg+attempts.length*2)/10,+(reg===0),+(a!==0)];for(let k=0;k<3;k++)all[fam][arm][j][k]+=v[k]/(H*C.length)}}}
 // Independent accounting replay: regenerate the exogenous seed tape using BigInt LCG.
 for(let j=0;j<L;j++){const {pub,secret}=generate(f,c,j,true);for(let ai=0;ai<ARMS.length;ai++){const rows=cell.filter(x=>x[1]===j&&x[2]===ai);check(rows.length===H,"count");let b=B,p=pub.p,last=p;
 for(let t=0;t<H;t++){const [cc,jj,aa,tt,start,obs,attempts,a,after,next,bb,reg]=rows[t];check(cc===c&&jj===j&&tt===t&&start===p&&attempts.length<=2,"row ordering");const n=nuisance(pub,c,t,p,last);check(JSON.stringify(obs)===JSON.stringify(n),"nuisance");last=n[0]===null?last:n[0];const seen=new Set;
 for(let k=0;k<attempts.length;k++){const [q,y]=attempts[k],s=secret[t];check(Number.isInteger(q)&&q>=0&&q<8&&b>=2,"replay legality");const er=!seen.has(q)&&s.erase[q];check(er===(y===null),"replay erasure");if(!er){const e=Math.abs(y-s.ys[pub.menu[q]]-s.noise[q][k]);maxReplayError=Math.max(maxReplayError,e);check(e<1e-12,"replay response")}seen.add(q);b-=2;p=1-p}
 check([0,1,2].includes(a)&&after===p&&bb===b&&reg===(a===0?5:((secret[t].ys[pub.goal[t][p]]>=0?1:2)===a?0:10)),"replay score");p^=pub.shift[t];check(next===p,"replay conveyor");replayCount++}}}data[fam][C[c]]=cell}
 for(const arm of ARMS){const vals=all[fam][arm];for(let k=0;k<3;k++)sum[fam][arm][["cost","quality","coverage"][k]]=vals.reduce((s,v)=>s+v[k],0)/L}}
 const comparisons=[];for(const f of F)for(const arm of controls)for(let k=0;k<3;k++){const d=all[f][arm].map((v,j)=>k===0?v[k]-all[f][candidate][j][k]:all[f][candidate][j][k]-v[k]);const mean=d.reduce((s,x)=>s+x,0)/L,se=Math.sqrt(d.reduce((s,x)=>s+(x-mean)**2,0)/(L*(L-1)));comparisons.push({family:f,control:arm,metric:["cost","quality","coverage"][k],mean,se,d})}
 const br=rng(0x98761a23),maxima=[];for(let b=0;b<2500;b++){const ix=Object.fromEntries(F.map(f=>[f,Array.from({length:L},()=>Math.floor(br()*L))]));let mx=0;for(const x of comparisons){if(x.se<1e-12)continue;const mean=ix[x.family].reduce((s,i)=>s+x.d[i],0)/L;mx=Math.max(mx,Math.abs((mean-x.mean)/x.se))}maxima.push(mx)}maxima.sort((a,b)=>a-b);const crit=maxima[Math.ceil(.95*maxima.length)-1];for(const x of comparisons){x.lower=x.mean-crit*x.se;x.upper=x.mean+crit*x.se;delete x.d}
 const qualified=[];for(const f of F)for(const arm of controls){const q=comparisons.filter(x=>x.family===f&&x.control===arm);if(q.every((x,i)=>x.lower>[.05,-.01,-.01][i]))qualified.push(f+"/"+arm)}
 const strongest=Object.fromEntries(F.map(f=>{const a=controls.reduce((a,b)=>sum[f][a].cost<=sum[f][b].cost?a:b);return [f,{arm:a,cost:sum[f][a].cost,candidate:sum[f][candidate].cost,benefit:sum[f][a].cost-sum[f][candidate].cost,oracleFloor:0,comparisons:comparisons.filter(x=>x.family===f&&x.control===a)}]}));
 return {summary:{status:"public development only",families:F,cells:C,arms:ARMS,candidate,controls,layoutsPerCell:L,ticks:H,kernelCount:K,kernels:kernels.map(k=>k.name),numericChecks:checks,numericMaxError:maxError,decisionRecords:records,simulatedDecisions:simulated,independentAccountingReplay:replayCount,replayMaxNumericError:maxReplayError,means:sum,strongest,operations:stats,diagnostics:Object.fromEntries(F.map(f=>[f,{matchedChargeMaskedCost:diagnostics[f].reduce((s,x)=>s+x.mask,0)/(C.length*L*H*10),swappedReplyHistoryCost:diagnostics[f].reduce((s,x)=>s+x.swap,0)/(C.length*L*H*10)}])),descriptiveBootstrap:{draws:2500,critical:crit,comparisons,qualified,required:controls.length*F.length},limitations:["Public synthetic screen; not preregistered confirmatory D2.","Moment-matched five-node quadrature and discounted fixed-bank continuation approximate the value of future information; no full adaptive global Bayes claim.","GP model conditioning exact under the common finite kernel prior; target generator outside that enumerated prior; tempered model weights generalized Bayes.","Single and independent rows duplicate joint exactly because nuisance is law-independent; privileged reset_truth and no_probe are diagnostics.","Accounting replay recomputes tapes, charges, legal actions, responses and regret; it does not independently optimize policies. Numeric conditioning crosscheck uses direct Cholesky; no Lean/native D1."]},data}
}
const fs=require("fs"),path=require("path"),out=process.argv[2];if(!out)throw Error("output directory required");fs.mkdirSync(out,{recursive:false});const r=openClassPilot();fs.writeFileSync(path.join(out,"open_class_corrected_summary.json"),JSON.stringify(r.summary,null,2)+"\n");for(const f of Object.keys(r.data))for(const c of Object.keys(r.data[f]))fs.writeFileSync(path.join(out,`open_class_corrected_${f}_${c}.json`),JSON.stringify(r.data[f][c])+"\n");console.log(JSON.stringify(r.summary.strongest,null,2));
