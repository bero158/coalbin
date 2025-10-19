<?xml version="1.0" encoding="UTF-8"?>
<xsl:stylesheet version="1.0" xmlns:xsl="http://www.w3.org/1999/XSL/Transform">

    <xsl:output method="html" />
    <xsl:template match="/">
        
        <html xmlns="http://www.w3.org/1999/xhtml">
        <head>
        <meta charset="utf-8"/>
        <script type="text/javascript" src="unixtime.js"></script> 
        <script type="text/javascript" src="geoloc.js"></script> 
        <link rel="stylesheet" type="text/css" href="coal.css" />
        </head>
        <body>
        <div id="wrap">
            <xsl:apply-templates/> 
        </div>
        <form  method="get" action="/updatetime" id="fnows" target="_self" />
        <form method="get" action="/storecfg" id="configure" target="_self" />
        <form method="post" action="/restart" id="restart" target="_top" onsubmit="return confirm('Are you sure you want to restart the device?');"/>
        <form method="cleardb" action="/cleardb" id="cleardb" target="_self" onsubmit="return confirm('Are you sure you want to clear the whole database? This actino cannot be undone.');"/>
        <form method="getntp" action="/getntp" id="getntp" target="_self" />
        <form method="post" action="/storehtmlfile" id="storehtmlfile" enctype="multipart/form-data" target="_self" />
        <form method="post" action="/restoredb" id="restoredb" enctype="multipart/form-data" target="_self" />
        <form method="get" action="/backupdb" id="backupdb" target="_self" />
        <form method="get" action="/updatefw" id="updatefw" target="_self" />        
        <form method="get" action="/forgetwifi" id="forgetwifi" target="_self" onsubmit="return confirm('Are you sure you want to forget the WiFi?');"/>                
        </body>
        </html>
    </xsl:template>

    <xsl:template match="info">
        <h1>Info</h1>
        <xsl:for-each select="fieldset">
         <fieldset>
            <legend><xsl:value-of select="@text" /></legend>
            <xsl:for-each select="row">
                <div id="row">
                    <div id="title">
                    <label>
                    <xsl:value-of select="text" />
                    </label>
                    </div>
                    <xsl:call-template name="objects" />
                </div>
               
            </xsl:for-each>
            
        </fieldset>
        </xsl:for-each>
        
    </xsl:template>
    <xsl:template match="settings">
        <h1>Configuration</h1>
        <xsl:for-each select="fieldset">
         <fieldset>
            <legend><xsl:value-of select="@text" /></legend>
            <xsl:for-each select="row">
            <div id="row">
                <div id="title">
                    <label>
                        <xsl:value-of select="name" />
                    </label>
                </div>
                <xsl:call-template name="objects" />
            </div>
            </xsl:for-each>
            <xsl:if test="@id=&quot;systs&quot;">
                <div id="row">
                    <div id="set-button">
                        <button form="updatefw" type="submit">Update Firmware</button>
                    </div>
                </div>
                <div id="row">
                    <div id="set-button">
                        <button form="backupdb" type="submit">Settings Backup</button>
                    </div>
                </div>
                <div id="row">
                    <div>
                        <input form="restoredb" id="fileinput" type="file" name="dbfl">Browse...</input>
                        <div id="set-button">
                            <button form="restoredb" type="submit">Settings Restore</button>
                        </div>
                    </div>
                </div>
                <div id="row">
                    <div>
                        <input form="storehtmlfile" id="fileinput" type="file" name="htmfl">Browse...</input>
                        <div id="set-button">
                            <button form="storehtmlfile" type="submit">Store HTML file</button>
                        </div>
                    </div>
                </div>
                <div id="row">
                    <div id="set-button">
                        <button form="restart" type="submit">Restart</button>
                    </div>
                </div>
                <div id="row">
                    <div id="set-button">
                        <button form="cleardb" type="submit">Clear Database</button>
                    </div>
                </div>
            </xsl:if>
            <xsl:if test="@id=&quot;sips&quot;">
            <div id="row">
                <div id="set-button">
                    <button form="forgetwifi" type="submit">Forget WiFi</button>
                </div>
            </div>
            </xsl:if>
        </fieldset>
        </xsl:for-each>
        <br />
        <div id="set-button">
            <button type='submit' form="configure">Save</button>
        </div>
        <br />
        <br />
      
    </xsl:template>
    <xsl:template name="objects">
            <div id="value">

            <xsl:choose>
            <xsl:when test="object=&quot;text&quot;">
                    <class>
                    <xsl:attribute name="id">
                        <xsl:value-of select="code" />
                    </xsl:attribute>
                    <xsl:value-of select="value" />
                </class>
                 
            </xsl:when>
            <xsl:when test="object=&quot;stime&quot;">
                <class>
                    <xsl:attribute name="id">
                        <xsl:value-of select="code" />
                    </xsl:attribute>
                </class>
                 <script>
                    document.getElementById("<xsl:value-of select="code" />").innerHTML = timeToHuman(<xsl:value-of select="value" />);
                </script> 
            </xsl:when>
            <xsl:when test="object=&quot;input&quot; or object=&quot;passwd&quot;">
                    <input form="configure">
                        <xsl:attribute name="value">
                            <xsl:value-of select="value" />
                        </xsl:attribute>
                        <xsl:if test="code=&quot;passw&quot;">
                            <xsl:attribute name="type">password</xsl:attribute>
                        </xsl:if>
                        <xsl:if test="object=&quot;passwd&quot;">
                            <xsl:attribute name="type">password</xsl:attribute>
                        </xsl:if>
                        <xsl:if test="code=&quot;lasts&quot;">
                            <xsl:attribute name="type">date</xsl:attribute>
                        </xsl:if>
                        <xsl:attribute name="id">
                            <xsl:value-of select="code" />
                        </xsl:attribute>
                        <xsl:attribute name="name">
                            <xsl:value-of select="code" />
                        </xsl:attribute>
                    </input>
            </xsl:when>
               
             <xsl:when test="object=&quot;select&quot;">
                <select form="configure">
                    <xsl:attribute name="value">
                        <xsl:value-of select="value" />
                    </xsl:attribute>
                     <xsl:attribute name="id">
                        <xsl:value-of select="code" />
                    </xsl:attribute>
                    <xsl:attribute name="name">
                        <xsl:value-of select="code" />
                    </xsl:attribute>
                    <xsl:choose>
                            <xsl:when test="code=&quot;unitss&quot;">
                            <option value="metric">
                                <xsl:if test="value=&quot;metric&quot;">
                                    <xsl:attribute name="selected">selected</xsl:attribute>
                                </xsl:if>
                                metric</option>
                            <option value="imperial">
                                <xsl:if test="value=&quot;imperial&quot;">
                                    <xsl:attribute name="selected">selected</xsl:attribute>
                                </xsl:if>                                
                                imperial</option>
                        </xsl:when>
                        <xsl:when test="code=&quot;tunit&quot;">
                            <option value="°C">
                                <xsl:if test="value=&quot;°C&quot;">
                                    <xsl:attribute name="selected">selected</xsl:attribute>
                                </xsl:if>
                                °C</option>
                            <option value="°F">
                                <xsl:if test="value=&quot;°F&quot;">
                                    <xsl:attribute name="selected">selected</xsl:attribute>
                                </xsl:if>
                                °F</option>
                        </xsl:when>
                        <xsl:when test="code=&quot;wunit&quot;">
                            <option value="kg">
                                <xsl:if test="value=&quot;kg&quot;">
                                    <xsl:attribute name="selected">selected</xsl:attribute>
                                </xsl:if>
                                kg</option>
                            <option value="lb">
                                <xsl:if test="value=&quot;lb&quot;">
                                    <xsl:attribute name="selected">selected</xsl:attribute>
                                </xsl:if>                                
                                lb</option>
                        </xsl:when>
                         <xsl:when test="code=&quot;timeserver&quot;">
                            
                            <option value="195.113.144.201">
                                <xsl:if test="value=&quot;195.113.144.201&quot;">
                                    <xsl:attribute name="selected">selected</xsl:attribute>
                                </xsl:if>
                            tik.cesnet.cz</option>
                            <option value="132.163.96.2">
                                    <xsl:if test="value=&quot;132.163.96.2&quot;">
                                        <xsl:attribute name="selected">selected</xsl:attribute>
                                </xsl:if>
                            time-b.timefreq.bldrdoc.gov</option>
                            <option value="132.163.96.3">
                                <xsl:if test="value=&quot;132.163.96.3&quot;">
                                    <xsl:attribute name="selected">selected</xsl:attribute>
                                </xsl:if>
                                time-c.timefreq.bldrdoc.gov</option>
                        </xsl:when>
                    </xsl:choose>
                </select>
            </xsl:when>
           
        </xsl:choose>
        </div>
        <div id="unit">
            <xsl:value-of select="unit" />
        </div>
        <xsl:if test="code=&quot;timeserver&quot;">
            <div id="set-button">
                <button type='submit' form="getntp">Get NTP Time</button>
            </div>
        </xsl:if>                
        <xsl:choose>
            <xsl:when test="code=&quot;rtcd&quot;">
                <script>
                    document.getElementById("rtcd").innerHTML = timeToHuman(<xsl:value-of select="value" />);
                </script> 
            </xsl:when>
            <xsl:when test="code=&quot;nows&quot;">
                <script>
                    document.getElementById("nows").value = timeToHuman(<xsl:value-of select="value" />);
                </script> 
            <div id="set-button">
            
            <input type="hidden" name="unows" id="unows" form="fnows"><xsl:attribute name="value"><xsl:value-of select="value" /></xsl:attribute></input>
                <button type="submit" form="fnows">
                <xsl:attribute name="onclick">
                        var time=Math.floor(new Date().getTime()/1000);
                        getElementById('unows').value=time;
                        document.getElementById('nows').value = timeToHuman(time);
                    </xsl:attribute>
                    Set Now
                </button>
            </div>
            </xsl:when>
            <xsl:when test="code=&quot;geocode&quot;">
                <div id="set-button">
                <button type="button" onclick="getLocation()">
                    Get Location
                </button>
                </div>
            </xsl:when>        
            <xsl:when test="code=&quot;empty&quot;">
                <div id="set-button">
                <button type="button">
                <xsl:attribute name="onclick">
                        getElementById('empty').value='<xsl:value-of select="../consumed" />'
                    </xsl:attribute>
                    Set Empty Bin
                </button>
                </div>
            </xsl:when>        
            <xsl:when test="code=&quot;timezone&quot;">
                <div id="set-button">
                <button type="button">
                <xsl:attribute name="onclick">
                        getElementById('timezone').value=new Date().getTimezoneOffset()/60;
                    </xsl:attribute>
                    Set Time Zone
                </button>
                </div>
            </xsl:when>        
        </xsl:choose>
            
    </xsl:template>

</xsl:stylesheet> 