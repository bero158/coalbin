<?xml version="1.0" encoding="UTF-8"?>
<xsl:stylesheet version="1.0" xmlns:xsl="http://www.w3.org/1999/XSL/Transform">
<xsl:output method="html" encoding="UTF-8" indent="yes" />
    <xsl:template match="/">
        <html xmlns="http://www.w3.org/1999/xhtml" xmlns:svg="http://www.w3.org/2000/svg">
<head>
    <meta charset="UTF-8" />
    <link rel="stylesheet" href="gauge.css" />
	<script src="gauge.js"></script>
</head>

<body>
	<img id="meter_needle" src="needle.svg" alt="" />
	<img id="meter" src="metter.svg" alt="" />
	<xsl:for-each select="root/row">
		<xsl:attribute name="value">
			<xsl:value-of select="value" />
		</xsl:attribute>
		<script>
			range_change_event(<xsl:value-of select="value" />);
		</script>
	</xsl:for-each> 
	</body>
	</html>
    </xsl:template>

</xsl:stylesheet> 