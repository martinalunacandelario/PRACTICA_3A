#ifndef WEBPAGE_H
#define WEBPAGE_H

// JavaScript page content - Quiz game
const String JAVASCRIPT_PAGE = "<!DOCTYPE html>\ 
<html>\ 
<head>\ 
<meta charset='UTF-8'>\ 
<style>\ 
body { font-family: Arial, sans-serif; margin: 40px; }\ 
.container { max-width: 600px; margin: 0 auto; padding: 20px; border: 1px solid #ccc; border-radius: 10px; }\ 
h1 { color: #0066cc; text-align: center; }\ 
h2 { color: #333; }\ 
.question { font-size: 18px; margin: 30px 0; }\ 
button { background-color: #0066cc; color: white; padding: 12px 24px; border: none; border-radius: 5px; cursor: pointer; font-size: 16px; }\ 
button:hover { background-color: #0052a3; }\ 
.answer { margin-top: 20px; padding: 15px; background-color: #e7f3fe; border-left: 6px solid #2196F3; display: none; }\ 
</style>\ 
</head>\ 
<body>\ 
<div class='container'>\ 
<h1>QUIZ</h1>\ 
<h2>Pregunta de Cultura General</h2>\ 
<div class='question'>\ 
<p>¿Cuál es el planeta más grande del sistema solar?</p>\ 
</div>\ 
<button type='button' onclick='mostrarSolucion()'>Solución</button>\ 
<div id='solucion' class='answer'>\ 
<p><strong>Respuesta:</strong> Júpiter es el planeta más grande del sistema solar. Tiene una masa más de 300 veces superior a la de la Tierra y su diámetro es aproximadamente 11 veces mayor.</p>\ 
</div>\ 
</div>\ 
<script>\ 
function mostrarSolucion() {\ 
document.getElementById('solucion').style.display = 'block';\ 
}\ 
</script>\ 
</body>\ 
</html>";


#endif