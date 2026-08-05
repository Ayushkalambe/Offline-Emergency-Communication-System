#ifndef HTML_PAGE_H
#define HTML_PAGE_H

const char MAIN_PAGE[] PROGMEM = R"rawliteral(

<!DOCTYPE html>
<html>

<head>

<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">

<title>Emergency Communication System</title>

<style>

body{
    font-family:Arial, sans-serif;
    background:#f2f2f2;
    margin:0;
    padding:20px;
}

.container{
    max-width:450px;
    margin:auto;
    background:white;
    padding:20px;
    border-radius:10px;
    box-shadow:0px 0px 15px rgba(0,0,0,0.2);
}

h2{
    text-align:center;
    color:#d32f2f;
}

input,
select,
textarea{

    width:100%;
    padding:12px;
    margin-top:12px;
    margin-bottom:12px;
    border:1px solid #ccc;
    border-radius:6px;
    font-size:16px;
    box-sizing:border-box;

}

textarea{
    height:120px;
    resize:none;
}

button{

    width:100%;
    padding:14px;
    background:#d32f2f;
    color:white;
    border:none;
    border-radius:6px;
    font-size:18px;
    cursor:pointer;

}

button:hover{
    background:#b71c1c;
}

.footer{
    margin-top:20px;
    text-align:center;
    color:#666;
    font-size:14px;
}

</style>

</head>

<body>

<div class="container">

<h2>Emergency SOS</h2>

<form action="/submit">

<input
type="text"
name="name"
placeholder="Your Name"
required>

<select name="type">

<option value="Medical">Medical</option>
<option value="Fire">Fire</option>
<option value="Flood">Flood</option>
<option value="Earthquake">Earthquake</option>
<option value="Accident">Accident</option>
<option value="Other">Other</option>

</select>

<input
type="number"
name="people"
placeholder="Number of People"
min="1"
required>

<textarea
name="message"
placeholder="Describe your emergency..."
required></textarea>

<button type="submit">
🚨 SEND SOS
</button>

</form>

<div class="footer">

ESP32 Emergency Communication System

</div>

</div>

</body>

</html>

)rawliteral";

#endif
