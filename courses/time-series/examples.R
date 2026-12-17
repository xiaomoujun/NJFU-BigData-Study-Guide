# 时间序列分析方法：基于原上机练习整理
# 仅使用 R 自带的 stats / graphics / datasets，无须外部数据。
# 推荐在 RStudio 中逐段运行。
set.seed(2026)

# 一、模拟平稳的 AR(2)、MA(2)、ARMA(2,1)
ar2 <- arima.sim(list(ar = c(1, -0.5)), n = 200)
ma2 <- arima.sim(list(ma = c(-0.8, 0.64)), n = 200)
arma21 <- arima.sim(list(ar = c(1, -0.5), ma = 0.8), n = 200)

draw_series <- function(x, title) {
  old <- par(mfrow = c(1, 3))
  on.exit(par(old))
  plot(x, main = title, xlab = "Time", ylab = "Value")
  acf(x, main = "ACF")
  pacf(x, main = "PACF")
}

draw_series(ar2, "AR(2)")
draw_series(ma2, "MA(2)")
draw_series(arma21, "ARMA(2,1)")

# 二、白噪声自相关检验
print(Box.test(arma21, lag = 12, type = "Ljung-Box"))

# 三、月度航空客运量：对数变换、普通差分、季节差分
ap <- datasets::AirPassengers
log_ap <- log(ap)
d1 <- diff(log_ap)
d1D1 <- diff(d1, lag = 12)
draw_series(log_ap, "Log AirPassengers")
draw_series(d1D1, "First + seasonal difference")

# 四、在对数原序列拟合示例模型
# (0,1,1)(0,1,1)[12] 为课堂上机使用的候选模型，不是任何数据的通用最优解。
fit <- arima(log_ap, order = c(0, 1, 1),
             seasonal = list(order = c(0, 1, 1), period = 12),
             method = "ML")
print(fit)
tsdiag(fit)
res <- na.omit(residuals(fit))
print(Box.test(res, lag = 24, type = "Ljung-Box", fitdf = 2))

# 在同一数据和可比较的模型下比较 BIC
alt <- arima(log_ap, order = c(1, 1, 1),
             seasonal = list(order = c(0, 1, 1), period = 12),
             method = "ML")
print(BIC(fit, alt))

# 五、预测未来 12 个月：对数尺度还原
pred <- predict(fit, n.ahead = 12)
median_forecast <- exp(pred$pred)
lower <- exp(pred$pred - 1.96 * pred$se)
upper <- exp(pred$pred + 1.96 * pred$se)
print(cbind(median = median_forecast, lower95 = lower, upper95 = upper))
# 指数还原是对数正态近似下的预测中位数；均值需要偏差修正。
ts.plot(ap, median_forecast, lower, upper, col = c(1, 2, 4, 4),
        lty = c(1, 1, 2, 2), main = "AirPassengers forecast",
        ylab = "Passengers (thousands)")
