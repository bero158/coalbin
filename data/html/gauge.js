function range_change_event(percent) {
	document.getElementById("meter_needle").style.transform = 'rotate(' + (270 + ((percent * 180) / 100)) + 'deg)';
}
        