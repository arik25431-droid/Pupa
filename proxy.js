export default async function handler(req, res) {
  // Формируем URL для официального API Telegram
  const targetUrl = "https://api.telegram.org" + req.url;

  // Перенаправляем запрос
  const response = await fetch(targetUrl);
  const data = await response.json();

  // Отправляем ответ от Telegram обратно в ваше приложение
  res.status(200).json(data);
}
