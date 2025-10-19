
function getLocation() {
  if (navigator.geolocation) {
    navigator.geolocation.getCurrentPosition(showPosition);
  } else { 
    alert("Geolocation is not supported by this browser.");
  }
}

function showPosition(position) {
    var x = document.getElementById("geocode");

  x.value =  position.coords.latitude + 
  "," + position.coords.longitude;
}