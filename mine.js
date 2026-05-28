const greetings = {
  'علي': `علي الغالي كل عام وأنت بخير بمناسبة عيد الأضحى! نسأل الله أن يعيده عليك وعلى أهلك باليمن والبركات وأن يحقق لك كل أمانيك.`,
  'احمد': `يا احمد عيد أضحى مبارك! جعله الله عيد فرح وصحة وسعادة وأسعد قلبك وحقق لك كل ما تتمنى.`,
  'حسين': `حسين العزيز تقبل الله منا ومنك صالح الأعمال. عيد أضحى مبارك وأدام عليك الفرح والسلام والعافية.`,
  'فاطمة': `فاطمة الغالية كل عام وأنت بخير في عيد الأضحى. أسأل الله أن يملأ أيامك بالسرور ويجعل هذا العيد بداية لكل خير.`,
  'زينب': `زينب الغالية عيد أضحى مبارك وكل عام وأنت بألف خير. أتمنى لك أياما مليئة بالحب والسعادة والنجاح.`
};

const guestNameInput = document.getElementById('guestName');
const loginButton = document.getElementById('loginButton');
const resultCard = document.getElementById('resultCard');
const resultTitle = document.getElementById('resultTitle');
const resultText = document.getElementById('resultText');

function showResult(name, message) {
  if (message) {
    resultTitle.textContent = `معايدة خاصة لـ ${name}`;
    resultText.textContent = message;
    resultCard.classList.add('show');
  } else {
    resultTitle.textContent = 'عذرا';
    resultText.textContent = 'الاسم غير موجود في قاعدة البيانات. الرجاء اختيار اسم صحيح.';
    resultCard.classList.add('show');
  }
}

function handleLogin() {
  const name = guestNameInput.value.trim();
  if (!name) {
    resultTitle.textContent = 'من فضلك اكتب اسما';
    resultText.textContent = 'ادخل اسما ثم اضغط عرض المعايدة.';
    resultCard.classList.add('show');
    return;
  }

  const greeting = greetings[name];
  showResult(name, greeting);
}

loginButton.addEventListener('click', handleLogin);
guestNameInput.addEventListener('keypress', event => {
  if (event.key === 'Enter') {
    event.preventDefault();
    handleLogin();
  }
});
