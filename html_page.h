#ifndef HTML_PAGES_H
#define HTML_PAGES_H

const char MAIN_PAGE[] PROGMEM = R"rawliteral(

<!DOCTYPE html>

<html>

<head>

<meta charset="UTF-8">

<title>Emergency SOS</title>

<style>

body{
font-family:Arial;
background:#f2f2f2;
text-align:center;
margin:20px;
}

input,select,textarea{

width:90%;
padding:10px;
margin:10px;

}

button{

width:95%;
padding:12px;
background:red;
color:white;
font-size:18px;
border:none;

}

</style>

</head>

<body>

<h2>Emergency Communication System</h2>

<form action="/submit">

<input type="text"
name="name"
placeholder="Your Name"
required>

<select name="type">

<option>Medical</option>
<option>Fire</option>
<option>Flood</option>
<option>Earthquake</option>
<option>Other</option>

</select>

<input
type="number"
name="people"
placeholder="Number of People">

<textarea
name="message"
placeholder="Emergency Details"></textarea>

<button type="submit">

SEND SOS

</button>

</form>

</body>

</html>

)rawliteral";

#endif
