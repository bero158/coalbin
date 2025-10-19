function timeToHuman(unixtime) {
    var theDate = new Date(unixtime * 1000);
    var options = { weekday: 'long', year: 'numeric', month: 'long', day: 'numeric' };
    dateString = theDate.toLocaleString(new Intl.DateTimeFormat(options));
    return dateString;
  }
  function dateToHuman(unixtime) {
    var theDate = new Date(unixtime * 1000);
    var options = { weekday: 'long', year: 'numeric', month: 'long', day: 'numeric' };
    dateString = theDate.toLocaleDateString(new Intl.DateTimeFormat(options));
    return dateString;
  }
  function humanToTime() {
    var humDate = new Date(Date.UTC(document.h2u.inYear.value,
      (stripLeadingZeroes(document.h2u.inMon.value)-1),
      stripLeadingZeroes(document.h2u.inDay.value),
      stripLeadingZeroes(document.h2u.inHr.value),
      stripLeadingZeroes(document.h2u.inMin.value),
      stripLeadingZeroes(document.h2u.inSec.value)));
      return (humDate.getTime()/1000.0);
  }
  function stripLeadingZeroes(input) {
    if((input.length > 1) && (input.substr(0,1) == "0")) {
      return input.substr(1);
    } else {
      return input;
    }
  }

  function addLeadingZeroes(input) {
    if((input<10)) return "0"+input.toString();
    return input.toString();
  }

  function secondsToHrt(seconds) {
    if (seconds < 60) return seconds+" s";
    if (seconds >= 60 && seconds < 3600) return Math.trunc(seconds/60).toString()+":"+(addLeadingZeroes(seconds%60))+" s";
    if (seconds >= 3600) return Math.trunc(seconds/3600).toString()+":"+addLeadingZeroes(Math.trunc((seconds/60)%60))+":"+addLeadingZeroes(seconds%60)+" s";;
  }