echo "========================================="
echo "   TESTING ALL INVALID MAPS"
echo "========================================="
echo ""

INVALID_DIR="resources/maps/invalid"
TOTAL=0
PASSED=0
FAILED=0

RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m'

for map in "$INVALID_DIR"/*.ber; do
    TOTAL=$((TOTAL + 1))
    MAP_NAME=$(basename "$map")
    
    echo -n "[$TOTAL] Testing: $MAP_NAME ... "
    
    OUTPUT=$(./so_long "$map" 2>&1)
    EXIT_CODE=$?
    
    if [ $EXIT_CODE -ne 0 ] && echo "$OUTPUT" | grep -q "^Error"; then
        echo -e "${GREEN}✓ PASS${NC}"
        PASSED=$((PASSED + 1))
    else
        echo -e "${RED}✗ FAIL${NC}"
        echo "  Expected: Error message with non-zero exit"
        echo "  Got: Exit code $EXIT_CODE"
        echo "  Output: $OUTPUT"
        FAILED=$((FAILED + 1))
    fi
done

echo ""
echo "========================================="
echo "   TEST SUMMARY"
echo "========================================="
echo -e "Total:  $TOTAL"
echo -e "Passed: ${GREEN}$PASSED${NC}"
echo -e "Failed: ${RED}$FAILED${NC}"
echo ""

if [ $FAILED -eq 0 ]; then
    echo -e "${GREEN}✓ All invalid maps correctly rejected!${NC}"
    exit 0
else
    echo -e "${RED}✗ Some tests failed!${NC}"
    exit 1
fi
