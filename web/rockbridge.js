// SPDX-License-Identifier: GPL-3.0-only
// Only the tab we just opened can receive its payload. File URLs have opaque
// origins, so also bind the handshake to a fresh token in the fragment.
function openRockTab(path,data,report){
  const token=Array.from(crypto.getRandomValues(new Uint32Array(4))).join('-');
  const url=new URL(path,location.href);
  url.hash='rock-transfer='+token;
  const child=window.open(url.href,'_blank');
  if(!child){report('Allow pop-ups for ROCK-1, then try again.');return}
  const timer=setTimeout(()=>{finish();report('No reply. Use Save song or Save backup to transfer manually.')},30000);
  function finish(){clearTimeout(timer);window.removeEventListener('message',ready)}
  function ready(e){
    if(e.source!==child||e.origin!==(url.protocol==="file:"?"null":url.origin)||e.data?.ready!==token)return;
    finish();
    child.postMessage({token,data},url.protocol==='file:'?'*':url.origin);
  }
  window.addEventListener('message',ready);
}
function receiveRockTab(accept){
  const token=new URLSearchParams(location.hash.slice(1)).get('rock-transfer');
  const parentTab=window.opener;
  if(!token||!parentTab)return;
  function receive(e){
    if(e.source!==parentTab||e.origin!==(location.protocol==="file:"?"null":location.origin)||e.data?.token!==token)return;
    window.removeEventListener('message',receive);
    window.opener=null;
    history.replaceState(null,'',location.href.split('#')[0]);
    accept(e.data.data);
  }
  window.addEventListener('message',receive);
  parentTab.postMessage({ready:token},location.protocol==='file:'?'*':location.origin);
}

window.openRockTab=openRockTab;window.receiveRockTab=receiveRockTab;
