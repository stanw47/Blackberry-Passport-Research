echo IRQ_TOP
pidin irq 2>&1 | sed -n '1,110p'
echo IRQ_TAIL
pidin irq 2>&1 | sed -n '110,260p'
echo IRQ_DONE
exit 0
