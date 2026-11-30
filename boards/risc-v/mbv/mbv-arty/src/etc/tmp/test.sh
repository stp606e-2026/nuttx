echo "=== mbv-arty test script (/tmp/test.sh) ==="
uname -a
echo "--- uptime"
cat /proc/uptime
echo "--- free"
free
echo "--- ps"
ps
echo "--- mount"
mount
echo "--- /proc/irqs"
cat /proc/irqs
echo "=== done ==="
