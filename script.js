const TOTAL_SEATS = 10;
let seatCounter = 1;          
let pnrCounter = 1001;        

let confirmed = [];         
let waitQueue = [];           
let pnrMap = {};              


function saveState(){
  localStorage.setItem('rr_confirmed', JSON.stringify(confirmed));
  localStorage.setItem('rr_wait', JSON.stringify(waitQueue));
  localStorage.setItem('rr_seat', seatCounter);
  localStorage.setItem('rr_pnr', pnrCounter);
}
function loadState(){
  try{
    const c = localStorage.getItem('rr_confirmed');
    const w = localStorage.getItem('rr_wait');
    const s = localStorage.getItem('rr_seat');
    const p = localStorage.getItem('rr_pnr');
    if(c) confirmed = JSON.parse(c);
    if(w) waitQueue = JSON.parse(w);
    if(s) seatCounter = parseInt(s,10);
    if(p) pnrCounter = parseInt(p,10);
    [...confirmed, ...waitQueue].forEach(p => pnrMap[p.pnr] = p);
  }catch(e){ console.warn('No saved state', e); }
}

class Passenger{
  constructor(name, age, gender, train){
    this.pnr = 'PNR' + (pnrCounter++);
    this.name = name;
    this.age = Number(age);
    this.gender = gender;
    this.train = train;
    this.seat = null;     
    this.status = 'WAITING';
  }
}


function bookTicket(name, age, gender, train){
  const p = new Passenger(name, age, gender, train);

  if(confirmed.length < TOTAL_SEATS){
    p.status = 'CONFIRMED';
    p.seat = seatCounter++;
    confirmed.push(p);         
  } else {
    p.status = 'WAITING';
    waitQueue.push(p);         
  }
  pnrMap[p.pnr] = p;           
  saveState();
  return p;
}


function cancelTicket(pnr){
  pnr = pnr.trim();
  const record = pnrMap[pnr];  

  if(!record){
    return { ok:false, message: `No booking found for PNR "${pnr}".` };
  }

  if(record.status === 'WAITING'){
   
    const idx = waitQueue.findIndex(x => x.pnr === pnr);
    if(idx !== -1) waitQueue.splice(idx,1);
    delete pnrMap[pnr];
    saveState();
    return { ok:true, message:`Waiting-list ticket ${pnr} (${record.name}) cancelled.` };
  }


  const idx = confirmed.findIndex(x => x.pnr === pnr);
  const freedSeat = confirmed[idx].seat;
  confirmed.splice(idx,1);      
  delete pnrMap[pnr];

  let promoMsg = '';
  if(waitQueue.length > 0){
    const promoted = waitQueue.shift();  
    promoted.status = 'CONFIRMED';
    promoted.seat = freedSeat;
    confirmed.push(promoted);
    promoMsg = ` Seat ${freedSeat} auto-assigned to ${promoted.name} (${promoted.pnr}) from the waiting list.`;
  }

  saveState();
  return { ok:true, message:`Ticket ${pnr} (${record.name}) cancelled.${promoMsg}` };
}

function searchPassengers(query){
  query = query.trim().toLowerCase();
  if(!query) return confirmed;
  const results = [];
  for(let i=0;i<confirmed.length;i++){                 
    const p = confirmed[i];
    if(p.name.toLowerCase().includes(query) || p.pnr.toLowerCase().includes(query)){
      results.push(p);
    }
  }
  return results;
}


function sortPassengers(key){
  
  const arr = confirmed;
  const n = arr.length;
  for(let i=0;i<n-1;i++){
    for(let j=0;j<n-1-i;j++){
      let a = arr[j][key], b = arr[j+1][key];
      if(typeof a === 'string'){ a = a.toLowerCase(); b = b.toLowerCase(); }
      if(a > b){
        const tmp = arr[j];
        arr[j] = arr[j+1];
        arr[j+1] = tmp;
      }
    }
  }
  saveState();
  renderConfirmed(confirmed);
  showMsg(`Confirmed list sorted by ${key}.`, 'ok');
}


function renderStats(){
  document.getElementById('statTotal').textContent = TOTAL_SEATS;
  document.getElementById('statConfirmed').textContent = confirmed.length;
  document.getElementById('statWaiting').textContent = waitQueue.length;
  document.getElementById('statLeft').textContent = Math.max(TOTAL_SEATS - confirmed.length, 0);
}

function renderConfirmed(list){
  const body = document.getElementById('confirmedBody');
  body.innerHTML = '';
  if(list.length === 0){
    body.innerHTML = '<tr class="empty-row"><td colspan="7">No matching confirmed passengers.</td></tr>';
    return;
  }
  list.forEach(p=>{
    const tr = document.createElement('tr');
    tr.innerHTML = `
      <td class="pnr">${p.pnr}</td>
      <td>${p.name}</td>
      <td>${p.age}</td>
      <td>${p.gender}</td>
      <td>${p.train}</td>
      <td>${p.seat}</td>
      <td><button class="btn-danger btn-small" onclick="quickCancel('${p.pnr}')">Cancel</button></td>
    `;
    body.appendChild(tr);
  });
}

function renderQueue(){
  const track = document.getElementById('queueTrack');
  track.innerHTML = '';
  if(waitQueue.length === 0){
    track.innerHTML = '<div class="flow-note">Queue is empty — no one is waiting.</div>';
    return;
  }
  waitQueue.forEach((p, i)=>{
    const card = document.createElement('div');
    card.className = 'queue-card';
    card.innerHTML = `
      <span class="pos">${i+1}</span>
      <b>${p.pnr}</b>
      ${p.name}<br>
      <span style="color:#7a6a4a">${p.train}</span><br>
      ${i===0 ? '<span class="queue-front-tag">◂ front of queue</span>' : ''}
    `;
    track.appendChild(card);
  });
}

function renderAll(){
  renderStats();
  renderConfirmed(confirmed);
  renderQueue();
}

function showMsg(text, type){
  const bar = document.getElementById('msgBar');
  const div = document.createElement('div');
  div.className = 'msg msg-' + type;
  div.textContent = text;
  bar.prepend(div);
  setTimeout(()=>{ div.remove(); }, 5000);
}

document.getElementById('bookForm').addEventListener('submit', function(e){
  e.preventDefault();
  const name = document.getElementById('pName').value.trim();
  const age = document.getElementById('pAge').value;
  const gender = document.getElementById('pGender').value;
  const train = document.getElementById('pTrain').value;

  if(!name || !age){ showMsg('Please enter a valid name and age.', 'err'); return; }

  const p = bookTicket(name, age, gender, train);


  const stub = document.getElementById('ticketStub');
  document.getElementById('stubPNR').textContent = p.pnr;
  document.getElementById('stubName').textContent = p.name;
  document.getElementById('stubTrain').textContent = p.train;
  document.getElementById('stubSeat').textContent = p.status === 'CONFIRMED' ? ('Seat ' + p.seat) : ('Queue position ' + waitQueue.length);
  const statusEl = document.getElementById('stubStatus');
  statusEl.textContent = p.status;
  statusEl.className = 'stub-status status-' + p.status;
  stub.classList.add('show');

  if(p.status === 'CONFIRMED'){
    showMsg(`Ticket confirmed for ${p.name} — Seat ${p.seat}, PNR ${p.pnr}.`, 'ok');
  } else {
    showMsg(`No seats left. ${p.name} added to the waiting list, PNR ${p.pnr}.`, 'wait');
  }

  this.reset();
  renderAll();
});

document.getElementById('cancelForm').addEventListener('submit', function(e){
  e.preventDefault();
  const pnr = document.getElementById('cancelPNR').value;
  if(!pnr.trim()){ showMsg('Enter a PNR to cancel.', 'err'); return; }
  const res = cancelTicket(pnr);
  showMsg(res.message, res.ok ? 'ok' : 'err');
  if(res.ok) document.getElementById('cancelPNR').value = '';
  renderAll();
});

function quickCancel(pnr){
  const res = cancelTicket(pnr);
  showMsg(res.message, res.ok ? 'ok' : 'err');
  renderAll();
}

function doSearch(){
  const q = document.getElementById('searchBox').value;
  renderConfirmed(searchPassengers(q));
}
function clearSearch(){
  document.getElementById('searchBox').value = '';
  renderConfirmed(confirmed);
}
document.getElementById('searchBox').addEventListener('input', doSearch);


loadState();
renderAll();
